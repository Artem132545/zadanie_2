#include "Network.h"
#include <iostream>
#include <fstream>
#include "Util.h"
#include <limits>
#include <queue>

using namespace std;

Network::Network()
{
    nextPipeID = 1;
    nextStationID = 1;
}

bool checkByRepair(const Pipe& p, bool underRepair)
{
    return p.getUnderRepair() == underRepair;
}

bool checkLessWorkshops(const Station& s, double percent)
{
    return s.getUnusedWorkshops() < percent;
}

bool checkMoreWorkshops(const Station& s, double percent)
{
    return s.getUnusedWorkshops() > percent;
}


void Network::AddPipe()
{
    Pipe p(nextPipeID++);

    cin >> p;

    int id = p.getID();

    pipes.emplace(id, p);

    cout << "Pipe added. ID: " << id << '\n';
}



void Network::AddStation()
{
    Station s(nextStationID++);

    cin >> s;

    int id = s.getID();

    stations.emplace(id, s);

    cout << "Station added. ID: " << id << '\n';
}


void Network::ViewAll() const
{
    cout << "\nPIPES:\n";

    if (pipes.empty())
        cout << "No pipes\n";

    for (const auto& item : pipes)
        cout << item.second << '\n';

    cout << "STATIONS:\n";

    if (stations.empty())
        cout << "No stations\n";

    for (const auto& item : stations)
        cout << item.second << '\n';

    cout << "CONNECTIONS:\n";

    if (connections.empty())
        cout << "No connections\n";

    for (const auto& item : connections)
    {
        cout << "Pipe " << item.first
            << ": station " << item.second.first
            << " -> station " << item.second.second << '\n';
    }
}

void Network::EditPipe()
{
    if (pipes.empty())
    {
        cout << "No pipes\n";
        return;
    }

    PrintID(pipes);

    int id;
    readNumber(id, "Enter pipe ID: ", 1);

    auto it = pipes.find(id);

    if (it == pipes.end())
    {
        cout << "Pipe not found\n";
        return;
    }

    cin >> it->second;

    cout << "Pipe edited\n";
}

void Network::EditStation()
{
    if (stations.empty())
    {
        cout << "No stations\n";
        return;
    }

    PrintID(stations);

    int id;
    readNumber(id, "Enter station ID: ", 1);

    auto it = stations.find(id);

    if (it == stations.end())
    {
        cout << "Station not found\n";
        return;
    }

    cin >> it->second;

    cout << "Station edited\n";
}

void Network::DeletePipe()
{
    if (pipes.empty())
    {
        cout << "No pipes\n";
        return;
    }

    PrintID(pipes);

    int id;
    readNumber(id, "Enter pipe ID: ", 1);

    if (pipes.erase(id))
    {
        connections.erase(id);
        cout << "Pipe deleted\n";
    }
    else
    {
        cout << "Pipe not found\n";
    }
}

void Network::DeleteStation()
{
    if (stations.empty())
    {
        cout << "No stations\n";
        return;
    }

    PrintID(stations);

    int id;
    readNumber(id, "Enter station ID: ", 1);

    if (stations.erase(id))
    {
        for (auto it = connections.begin(); it != connections.end();)
        {
            if (it->second.first == id || it->second.second == id)
                it = connections.erase(it);
            else
                ++it;
        }

        cout << "Station deleted\n";
    }
    else
    {
        cout << "Station not found\n";
    }
}

vector<int> Network::FindPipes()
{
    vector<int> found;

    if (pipes.empty())
    {
        cout << "No pipes\n";
        return found;
    }

    int choice;

    readNumber(choice,"Find pipes by 1 - name, 2 - repair: ", 1, 2);

    if (choice == 1)
    {
        string name;
        readName(name, "Part of pipe name: ");

        found = findAndOutputObjectsByFilter(pipes, checkByName<Pipe>, name);
    }
    else
    {
        bool repair;

        readNumber(repair,"Under repair (0 - no, 1 - yes): ", false, true);

        found = findAndOutputObjectsByFilter(pipes, checkByRepair, repair);
    }

    cout << "Found pipes: " << found.size() << '\n';

    return found;
}


vector<int> Network::FindStations()
{
    vector<int> found;

    if (stations.empty())
    {
        cout << "No stations\n";
        return found;
    }

    int choice;

    readNumber(choice,"Find stations by 1 - name, 2 - unused percent: ", 1, 2);

    if (choice == 1)
    {
        string name;

        readName(name, "Part of station name: ");

        found = findAndOutputObjectsByFilter(stations, checkByName<Station>, name);
    }
    else
    {
        double percent;

        readNumber(percent,"Enter unused workshops percent (0-100): ", 0.0, 100.0);

        int comparison;

        readNumber(comparison,"1 - less than entered percent, 2 - more than entered percent: ",1, 2);

        if (comparison == 1)
        {
            found = findAndOutputObjectsByFilter(stations, checkLessWorkshops, percent);
        }
        else
        {
            found = findAndOutputObjectsByFilter(stations, checkMoreWorkshops, percent);
        }
    }

    cout << "Found stations: " << found.size() << '\n';

    return found;
}


void Network::SearchPipes()
{
    FindPipes();
}

void Network::SearchStations()
{
    FindStations();
}

void Network::BatchOperation(const vector<int>& ids)
{
    int action;

    readNumber(action,"1 - delete, 2 - toggle repair: ", 1, 2);

    if (action == 1)
    {
        for (int id : ids)
        {
            pipes.erase(id);
            connections.erase(id);
        }

        cout << "Pipes deleted\n";
    }
    else
    {
        for (int id : ids)
            pipes.at(id).editUnderRepair();

        cout << "Pipes edited\n";
    }
}

void Network::BatchEditPipes()
{
    vector<int> found = FindPipes();

    if (found.empty())
        return;

    int choice;

    readNumber(choice, "1 - all found, 2 - specific IDs, 0 - cancel: ", 0, 2);

    if (choice == 0)
        return;

    vector<int> chosen;

    if (choice == 1)
        chosen = found;
    else
        chosen = inputSpecificIDs(found);

    if (chosen.empty())
        return;

    BatchOperation(chosen);
}


void Network::ConnectStations()
{
    if (stations.size() < 2)
    {
        cout << "At least two stations are required\n";
        return;
    }

    PrintID(stations);

    int fromID, toID, diameter;

    readNumber(fromID, "Input station ID: ", 1);
    readNumber(toID, "Output station ID: ", 1);

    if (fromID == toID ||stations.find(fromID) == stations.end() ||stations.find(toID) == stations.end())
    {
        cout << "Wrong station IDs\n";
        return;
    }

    readDiameter(diameter);

    int pipeID = 0;

    for (const auto& item : pipes)
    {
        if (item.second.getDiameter() == diameter && connections.find(item.first) == connections.end())
        {
            pipeID = item.first;
            break;
        }
    }

    if (pipeID == 0)
    {
        cout << "No free pipe of this diameter. Create a new pipe:\n";

        Pipe p(nextPipeID++);

        p.Input(diameter);

        pipeID = p.getID();

        pipes.emplace(pipeID, p);
    }

    connections.emplace(pipeID, make_pair(fromID, toID));

    cout << "Pipe " << pipeID << " connected station "
        << fromID << " -> station " << toID << '\n';
}



void Network::TopologicalSort() const
{
    if (stations.empty())
    {
        cout << "No stations\n";
        return;
    }

    unordered_map<int, int> indegree;
    unordered_map<int, bool> used;
    vector<int> result;

    for (const auto& item : stations)
    {
        indegree[item.first] = 0;
        used[item.first] = false;
    }

    for (const auto& item : connections)
    {
        int toID = item.second.second;
        indegree[toID]++;
    }

    for (int i = 0; i < static_cast<int>(stations.size()); i++)
    {
        int currentID = -1;

        for (const auto& item : stations)
        {
            int id = item.first;

            if (!used[id] && indegree[id] == 0)
            {
                if (currentID == -1 || id < currentID)
                    currentID = id;
            }
        }

        if (currentID == -1)
        {
            cout << "Topological sorting is impossible: cycle detected\n";
            return;
        }

        result.push_back(currentID);
        used[currentID] = true;

        for (const auto& item : connections)
        {
            int fromID = item.second.first;
            int toID = item.second.second;

            if (fromID == currentID)
                indegree[toID]--;
        }
    }

    cout << "Topological order: ";

    for (int id : result)
        cout << id << " ";

    cout << '\n';
}


bool Network::ReadStationPair(int& fromID, int& toID) const
{
    if (stations.size() < 2)
    {
        cout << "At least two stations are required\n";
        return false;
    }

    PrintID(stations);

    readNumber(fromID, "Input station ID: ", 1);
    readNumber(toID, "Output station ID: ", 1);

    if (fromID == toID ||
        stations.find(fromID) == stations.end() ||
        stations.find(toID) == stations.end())
    {
        cout << "Wrong station IDs\n";
        return false;
    }

    return true;
}


void Network::ShortestPath() const
{
    int fromID, toID;

    if (!ReadStationPair(fromID, toID))
        return;

    const double INF = numeric_limits<double>::infinity();

    unordered_map<int, double> dist;
    unordered_map<int, bool> used;
    unordered_map<int, int> previousPipe;
    unordered_map<int, vector<int>> outgoing;

    for (const auto& item : stations)
    {
        dist[item.first] = INF;
        used[item.first] = false;
    }

    for (const auto& item : connections)
        outgoing[item.second.first].push_back(item.first);

    dist[fromID] = 0;

    for (int i = 0; i < static_cast<int>(stations.size()); ++i)
    {
        int currentID = -1;
        double best = INF;

        for (const auto& item : stations)
        {
            int id = item.first;

            if (!used[id] && dist[id] < best)
            {
                best = dist[id];
                currentID = id;
            }
        }

        if (currentID == -1 || currentID == toID)
            break;

        used[currentID] = true;

        for (int pipeID : outgoing[currentID])
        {
            int nextID = connections.at(pipeID).second;

            double weight = pipes.at(pipeID).getWeight();

            if (used[nextID] || weight == INF)
                continue;

            double newDist = dist[currentID] + weight;

            if (newDist < dist[nextID])
            {
                dist[nextID] = newDist;
                previousPipe[nextID] = pipeID;
            }
        }
    }

    if (dist[toID] == INF)
    {
        cout << "Path not found\n";
        return;
    }

    vector<int> path;

    int currentID = toID;

    while (currentID != fromID)
    {
        int pipeID = previousPipe.at(currentID);

        path.push_back(pipeID);

        currentID = connections.at(pipeID).first;
    }

    cout << "Shortest path: " << fromID;

    for (int i = static_cast<int>(path.size()) - 1; i >= 0; --i)
    {
        int pipeID = path[i];

        cout << " --(pipe " << pipeID << ")--> "
            << connections.at(pipeID).second;
    }

    cout << "\nTotal length: " << dist[toID] << " km\n";
}


void Network::MaxFlow() const
{
    int fromID, toID;

    if (!ReadStationPair(fromID, toID))
        return;

    unordered_map<int, unordered_map<int, long long>> residual;

    for (const auto& item : stations)
        residual[item.first];

    for (const auto& item : connections)
    {
        int pipeID = item.first;

        int u = item.second.first;
        int v = item.second.second;

        int capacity = pipes.at(pipeID).getCapacity();

        if (capacity == 0)
            continue;

        residual[u][v] += capacity;
        residual[v][u] += 0;
    }

    long long maxFlow = 0;

    while (true)
    {
        unordered_map<int, int> parent;

        queue<int> q;

        parent[fromID] = fromID;

        q.push(fromID);

        while (!q.empty() &&
            parent.find(toID) == parent.end())
        {
            int u = q.front();

            q.pop();

            for (const auto& edge : residual.at(u))
            {
                int v = edge.first;

                if (edge.second > 0 &&
                    parent.find(v) == parent.end())
                {
                    parent[v] = u;

                    q.push(v);

                    if (v == toID)
                        break;
                }
            }
        }

        if (parent.find(toID) == parent.end())
            break;

        long long pathFlow = numeric_limits<long long>::max();

        for (int v = toID; v != fromID; v = parent.at(v))
        {
            int u = parent.at(v);

            if (residual[u][v] < pathFlow)
                pathFlow = residual[u][v];
        }

        for (int v = toID; v != fromID; v = parent.at(v))
        {
            int u = parent.at(v);

            residual[u][v] -= pathFlow;
            residual[v][u] += pathFlow;
        }

        maxFlow += pathFlow;
    }

    cout << "Maximum flow: " << maxFlow << " units\n";
}


bool Network::Save(const string& filename) const
{
    ofstream file(filename);

    if (!file)
        return false;

    for (const auto& item : pipes)
    {
        file << "PIPE\n";
        file << item.second;
    }

    for (const auto& item : stations)
    {
        file << "STATION\n";
        file << item.second;
    }

    for (const auto& item : connections)
    {
        file << "CONNECTION\n"
            << item.first << '\n'
            << item.second.first << '\n'
            << item.second.second << '\n';
    }

    file << "NEXT_PIPE_ID\n";
    file << nextPipeID << '\n';

    file << "NEXT_STATION_ID\n";
    file << nextStationID << '\n';

    file.close();

    return file.good();
}



bool Network::Load(const string& filename)
{
    ifstream file(filename);

    if (!file)
        return false;

    pipes.clear();
    stations.clear();
    connections.clear();

    string type;

    while (getline(file, type))
    {
        if (type == "PIPE")
        {
            int savedID;

            file >> savedID;
            file.ignore(10000, '\n');

            Pipe p(savedID);
            file >> p;
            file.ignore(10000, '\n');

            pipes.emplace(p.getID(), p);

            if (savedID >= nextPipeID)
                nextPipeID = savedID + 1;
        }
        else if (type == "STATION")
        {
            int savedID;

            file >> savedID;
            file.ignore(10000, '\n');

            Station s(savedID);
            file >> s;
            file.ignore(10000, '\n');

            stations.emplace(s.getID(), s);

            if (savedID >= nextStationID)
                nextStationID = savedID + 1;
        }
        else if (type == "CONNECTION")
        {
            int pipeID, fromID, toID;

            if (!(file >> pipeID >> fromID >> toID))
                return false;

            file.ignore(10000, '\n');

            if (pipes.find(pipeID) == pipes.end() ||
                stations.find(fromID) == stations.end() ||
                stations.find(toID) == stations.end() ||
                fromID == toID ||
                connections.find(pipeID) != connections.end())
                return false;

            connections.emplace(pipeID, make_pair(fromID, toID));
        }
        else if (type == "NEXT_PIPE_ID")
        {
            int savedNextID;

            file >> savedNextID;
            file.ignore(10000, '\n');

            if (savedNextID > nextPipeID)
                nextPipeID = savedNextID;
        }
        else if (type == "NEXT_STATION_ID")
        {
            int savedNextID;

            file >> savedNextID;
            file.ignore(10000, '\n');

            if (savedNextID > nextStationID)
                nextStationID = savedNextID;
        }
    }

    return true;
}


void Network::SaveInteractive() const
{
    string filename;

    readName(filename, "Filename to save: ");

    if (Save(filename))
        cout << "Data saved\n";
    else
        cout << "File saving error\n";
}

void Network::LoadInteractive()
{
    string filename;

    readName(filename, "Filename to load: ");

    if (Load(filename))
        cout << "Data loaded\n";
    else
        cout << "File loading error\n";
}
