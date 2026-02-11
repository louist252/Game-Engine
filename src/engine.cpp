#include "../include/engine.h"

Engine::Engine(int windowWidth, int windowHeight, bool isServer, bool networkingEnabled) : timeline(nullptr, 60.0f), threadPool(2), inputManager(eventManager, timeline){
	this->networkingEnabled = networkingEnabled;
	this->isServer = isServer;
	// Initialize the SDL library
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
		return;
	}

	if (!isServer) {
		window = SDL_CreateWindow("Group16_GameEngineProject", windowWidth, windowHeight, 0);
		if (!window) {
			SDL_Log("Couldn't create window: %s", SDL_GetError());
			SDL_Quit();
			return;
		}

		renderer = SDL_CreateRenderer(window, nullptr);
		if (!renderer) {
			SDL_Log("Couldn't create renderer: %s", SDL_GetError());
			SDL_DestroyWindow(window);
			SDL_Quit();
			return;
		}

		if (networkingEnabled) {
			ClientInitialize();
		}
	}
	else if (networkingEnabled) {
		ServerInitialize();
	}
}

Engine::~Engine() {
	if (renderer) {
		SDL_DestroyRenderer(renderer);
	}
	if (window) {
		SDL_DestroyWindow(window);
	}

	eManager.clearEntities();
}

// Some helper functions for networking with events

// Takes some given data data and adds it to the frame
template <class T>
inline void appendData(std::vector<uint8_t>& frame, T& data) {
	// Get the current size of the frame
	const size_t off = frame.size();

	// Resize the frame to fit the new data
	frame.resize(off + sizeof(T));

	// Copy the data into the frame
	std::memcpy(frame.data() + off, &data, sizeof(T));
}

// Takes multiple instances of data and adds it to the frame
template <class T>
static inline void appendArray(std::vector<uint8_t>& frame, T* data, size_t count) {
	// Amount of bytes that will be written to the frame
	const size_t bytes = count * sizeof(T);

	// Get the current size of the frame
	const size_t off = frame.size();

	// Resize the frame to fit the new data
	frame.resize(off + bytes);
	std::memcpy(frame.data() + off, data, bytes);
}

// Reads data from the frame
template <class T>
static inline void readData(const uint8_t*& frame, T& out) {
	// Copy some data from the frame to the given variable(likely a struct)
	std::memcpy(&out, frame, sizeof(T));

	// Once the data is read, move the pointer
	frame += sizeof(T);
}

bool Engine::isRunning() {
	return running;
}

SDL_Renderer* Engine::GetRenderer() {
	return renderer;
}

Entity& Engine::CreateEntity(float xPos, float yPos, float xSize, float ySize) {
	return eManager.createEntity(xPos, yPos, xSize, ySize, IsServer());
}

void Engine::DestroyEntity(Entity& destroyingEntity) {
	eManager.destroyEntity(destroyingEntity, IsServer());
}

bool Engine::isColliding(Entity& entity) {
	return eManager.isColliding(entity);
}

Time* Engine::GetTimeline() {
	return &timeline;
}

InputManager* Engine::GetInputManager() {
	return &inputManager;
}

Threadpool* Engine::GetThreadPool() {
	return &threadPool;
}

void Engine::applyPhysics(std::vector<std::unique_ptr<Entity>>& entities)
{
	for (auto& entity : entities) {
		Physics::applyGravity(*entity);
	}
}

EventManager* Engine::GetEventManager() {
	return &eventManager;
}

Camera* Engine::GetCamera() {
	return &camera;
}

void Engine::ClientInitialize()
{
	// Make the context for the client
	context = std::make_unique<zmq::context_t>(1);

	// Open up the socket to request a port number to connect to
	zmq::socket_t initialPort(*context, zmq::socket_type::req);

	// Connect to that port
	initialPort.connect(("tcp://localhost:" + std::to_string(INITIAL_PORT)).c_str());

	// Send a nice hello so the server will give us what we want(a port)
	initialPort.send(zmq::buffer("hello"), zmq::send_flags::none);

	// Grab the port from the server
	zmq::message_t assignedPort;
	if (!initialPort.recv(assignedPort, zmq::recv_flags::none)) {
		SDL_Log("Could not connect to server");
		running = false;
		return;
	}
	// Reply with the port that you recieved back to the server(not necessary but we do need to send a message back)
	std::string reply(static_cast<char*>(assignedPort.data()), assignedPort.size());
	int result = std::sscanf(reply.c_str(), "%d", &clientPort);
	if (result == 1) {
		printf("%d", clientPort);
	}

	// Close the port, we don't need to communicate to the server through this anymore
	initialPort.close();

	// Open up the socket to be able to send and recieve actual game info
	requestSocket = std::make_unique<zmq::socket_t>(*context, zmq::socket_type::req);

	// Connect to the server
	requestSocket->connect(("tcp://localhost:" + std::to_string(clientPort)).c_str());
}

void Engine::ServerInitialize()
{
	// Create a context for the server
	context = std::make_unique<zmq::context_t>(1);

	// Start listening for clients wanting to join
	initialPortThread = std::thread(&Engine::HandleIncomingClients, this);
}

void Engine::HandleClient()
{
	// Create packets for entities
	std::vector<EntityPacket> entitySnapshot = eManager.createEntityPackets(IsServer());

	// Get a vector of raised events
	std::vector<EventPacket> eventSnapshot = eventManager.createEventPackets();

	// Create the starter packet that holds the information about how many entities and events are being sent
	StartPacket start{static_cast<int>(entitySnapshot.size()), static_cast<int>(eventSnapshot.size())};

	// This frame will hold the information that will be sent over the network to be deserialized
	std::vector<uint8_t> frame;

	// Put the startpacket at the beginning of the frame
	appendData(frame, start);

	// Put all of the entities into the frame first
	if (!entitySnapshot.empty()) {
		appendArray(frame, entitySnapshot.data(), entitySnapshot.size());
	}

	// Now get each event header and then the respective parameters and put those into the frame
	for (const auto& eventPacket : eventSnapshot) {
		// Add the header of the event to the frame
		appendData(frame, eventPacket.header);

		// Add the parameters of the event to the grame
		if (!eventPacket.params.empty()) {
			appendArray(frame, eventPacket.params.data(), eventPacket.params.size()); // params
		}
	}

	// Now put that frame into the zmq message
	zmq::message_t requestMessage(frame.size());
	if (!frame.empty()) {
		std::memcpy(requestMessage.data(), frame.data(), frame.size());
	}

	// Send off to the server now
	requestSocket->send(requestMessage, zmq::send_flags::none);

	// Wait for a reply
	zmq::message_t replyMessage;
	zmq::recv_result_t result = requestSocket->recv(replyMessage, zmq::recv_flags::none);

	// Server will reply with only entities
	size_t packetCount = replyMessage.size() / sizeof(EntityPacket);
	if (packetCount > 0) {
		std::vector<EntityPacket> packets(packetCount);
		std::memcpy(packets.data(), replyMessage.data(), replyMessage.size());
		eManager.applyPackets(packets, IsServer());
	}
}

void Engine::HandleRequest(int port)
{
	zmq::socket_t replySocket(*context, zmq::socket_type::rep);
	replySocket.bind(("tcp://*:" + std::to_string(port)).c_str());

	while (running) {
		zmq::message_t request;
		if (!replySocket.recv(request, zmq::recv_flags::none)) {
			continue;
		}

		// Convert the message into the frame that was sent
		const uint8_t* frame = static_cast<uint8_t*>(request.data());
		const uint8_t* frameEnd = frame + request.size();

		// Grab the start packet to know how many entities and events there are
		StartPacket startPacket{};
		readData(frame, startPacket);

		// Get entities from the frame
		std::vector<EntityPacket> entities;
		entities.reserve(startPacket.entityNum);

		for (int i = 0; i < startPacket.entityNum; ++i) {
			// Create entity packet
			EntityPacket entityPacket{};

			// Read in the entity packet into the struct
			readData(frame, entityPacket);

			// Add it to the list of entities
			entities.push_back(entityPacket);
		}

		// Get the events from the frame
		std::vector<EventPacket> events;
		events.reserve(startPacket.eventNum);

		// For each event
		for (int i = 0; i < startPacket.eventNum; ++i) {
			// Get the event header
			EventHeaderPacket eventHeaderPacket{};
			readData(frame, eventHeaderPacket);

			EventPacket eventPacket{};
			eventPacket.header = eventHeaderPacket;

			eventPacket.params.resize(eventHeaderPacket.paramCount);
			for (int j = 0; j < eventHeaderPacket.paramCount; ++j) {
				readData(frame, eventPacket.params[j]);
			}

			events.push_back(std::move(eventPacket));
		}

		// Apply the entities to the current game state
		{
			std::lock_guard<std::mutex> lock(networkMutex);
			eManager.applyPackets(entities, true);
		}

		// Loop through each event packet now that they have been created
		for (auto& eventPacket : events) {
			// Create a new event
			Event* event = new Event();

			// Get the name of the event
			event->name = std::string(eventPacket.header.eventName);
			event->priority = event->priority;

			// For each parameter, put them into the event object
			for (auto& param : eventPacket.params) {
				// Get parameter name
				std::string parameterName = param.eventParamName;

				// Get parameter data
				variant variant{};
				variant.m_Type = param.value.m_Type;
				variant.data = param.value.data;

				// Put the parameter into the event object
				event->parameters.emplace(std::move(parameterName), variant);
			}

			// Now that the event is fully recreated by the server, queue it
			eventManager.raise(event);
		}

		// Create entity packets to be sent to the client
		std::vector<EntityPacket> gameSnapshot;
		{
			std::lock_guard<std::mutex> lock(networkMutex);
			gameSnapshot = eManager.createEntityPackets(std::nullopt);
		}

		// Reply with entity data
		zmq::message_t msg(gameSnapshot.size() * sizeof(EntityPacket));
		if (!gameSnapshot.empty()) {
			std::memcpy(msg.data(), gameSnapshot.data(), msg.size());
		}
		replySocket.send(msg, zmq::send_flags::none);
	}
}

bool Engine::IsServer() {
	return isServer;
}

void Engine::HandleIncomingClients()
{
	Time initTimeline(nullptr, 30);
	// Open up socket to hand out ports to clients
	zmq::socket_t initialPort(*context, zmq::socket_type::rep);
	initialPort.bind(("tcp://*:" + std::to_string(INITIAL_PORT)).c_str());

	int64_t lastTic = -1;
	while (running) {
		printf("Searching far and wide");
		int64_t t = initTimeline.GetTime();
		if (t != lastTic) {
			// Wait for a hello from the client
			zmq::message_t hello;
			if (!initialPort.recv(hello, zmq::recv_flags::none)) {
				printf("Not found");
				continue;
			}

			// Give a new port to the client once a hello is recieved
			int newPort = sharedData.nextPort.fetch_add(1);
			printf("%d", newPort);

			// Create a thread that will have back and forth communication with the client, I love asynchronicity!
			networkWorkers.emplace_back(&Engine::HandleRequest, this, newPort);

			std::string reply = std::to_string(newPort);
			initialPort.send(zmq::buffer(reply), zmq::send_flags::none);
			lastTic = t;
		}
	}
}

void Engine::Clear() {
	// Set Background color to blue
	SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
	// Clear screen
	SDL_RenderClear(renderer);
}

void Engine::Update() {
	int64_t currTime = timeline.GetTime();
    if (currTime != lastTime) {
		// Handle event of window close i.e. quit
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				running = false;
				eManager.destroyEntities(IsServer());
			}
		}

		if (!isServer && networkingEnabled) {
			// Request information from the server and apply it to the current game state
			HandleClient();
		}

		inputManager.update();

		// If you're either the server or client, you still must apply physics and resolve collisions
		applyPhysics(eManager.getEntityList());
		eManager.resolveCollisions();

		eventManager.processEvents();

		// All entities that have the destroy flag enabled wil be freed
		eManager.freeEntities();

		// If you are the client
		if (!isServer || !networkingEnabled) {
			// Clear screen
			Clear();

			// Render the objects
			eManager.renderAll(renderer, GetCamera());

			// Display them on the screen
			SDL_RenderPresent(renderer);
		}
		lastTime = currTime;
		threadPool.Wait();
	}
}