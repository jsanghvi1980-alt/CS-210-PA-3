#include "Network.h"
#include <iostream>

// ===================== GIVEN HELPERS =====================

bool Network::nextLine(std::ifstream& in, std::string& line) {
    std::string raw;

    while (std::getline(in, raw)) {
        int start = 0;

        while (start < (int)raw.size() &&
               (raw[start] == ' ' || raw[start] == '\t')) {
            start++;
        }

        line = raw.substr(start);

        if (!line.empty() &&
            line[line.size() - 1] == '\r') {
            line = line.substr(0, line.size() - 1);
        }

        if (!line.empty()) {
            return true;
        }
    }

    return false;
}

void Network::splitFirst(const std::string& line,
                         std::string& first,
                         std::string& rest) const {
    int space = (int)line.find(' ');

    if (space < 0) {
        first = line;
        rest = "";
        return;
    }

    first = line.substr(0, space);
    rest = line.substr(space + 1);
}

int Network::indexOf(const std::string& name) const {
    if (index_.count(name) == 0) {
        return -1;
    }

    return index_.at(name);
}

// ===================== SETUP =====================

Network::Network() : people_(nullptr), graph_(MAX_PEOPLE) {
    people_ = new Person*[MAX_PEOPLE];

    for (int i = 0; i < MAX_PEOPLE; i++) {
        people_[i] = nullptr;
    }
}

Network::~Network() {
    for (int i = 0; i < graph_.numVertices(); i++) {
        delete people_[i];
    }

    delete[] people_;
}

bool Network::load(const std::string& fileName) {
    std::ifstream in(fileName);

    if (!in.is_open()) {
        std::cout << "Error: could not open file "
                  << fileName << std::endl;
        return false;
    }

    std::string line;

    while (nextLine(in, line)) {
        std::string keyword;
        std::string rest;

        splitFirst(line, keyword, rest);

        if (keyword == "PERSON") {
            std::string name;
            std::string bio;

            splitFirst(rest, name, bio);

            if (index_.count(name) != 0) {
                std::cout << "Error: " << name
                          << " is listed twice." << std::endl;
                return false;
            }

            int vertex = graph_.addVertex();

            if (vertex == -1) {
                std::cout << "Error: too many people."
                          << std::endl;
                return false;
            }

            people_[vertex] = new Person(name, bio);
            index_[name] = vertex;
        }
        else if (keyword == "FRIENDS") {
            std::string first;
            std::string second;

            splitFirst(rest, first, second);

            int a = indexOf(first);

            if (a == -1) {
                std::cout << "Error: " << first
                          << " is not in the network." << std::endl;
                return false;
            }

            int b = indexOf(second);

            if (b == -1) {
                std::cout << "Error: " << second
                          << " is not in the network." << std::endl;
                return false;
            }

            if (!graph_.addEdge(a, b)) {
                std::cout << "Error: bad friendship "
                          << first << " " << second
                          << "." << std::endl;
                return false;
            }
        }
        else {
            std::cout << "Error: unknown line: "
                      << line << std::endl;
            return false;
        }
    }

    return true;
}

// ===================== SEARCHING =====================

void Network::bfs(int start, int* parent, int* dist) const {
    int n = graph_.numVertices();

    for (int v = 0; v < n; v++) {
        parent[v] = -1;
        dist[v] = -1;
    }

    Queue<int> queue;

    dist[start] = 0;
    queue.enqueue(new int(start));

    while (!queue.isEmpty()) {
        int* currentPointer = queue.dequeue();
        int current = *currentPointer;

        delete currentPointer;

        Node<int>* neighbor = graph_.neighbors(current);

        while (neighbor != nullptr) {
            int next = *neighbor->data;

            if (dist[next] == -1) {
                dist[next] = dist[current] + 1;
                parent[next] = current;
                queue.enqueue(new int(next));
            }

            neighbor = neighbor->next;
        }
    }
}

void Network::degreesOfSeparation(const std::string& a,
                                   const std::string& b) const {
    int start = indexOf(a);

    if (start == -1) {
        std::cout << "Error: " << a
                  << " is not in the network." << std::endl;
        return;
    }

    int finish = indexOf(b);

    if (finish == -1) {
        std::cout << "Error: " << b
                  << " is not in the network." << std::endl;
        return;
    }

    if (start == finish) {
        std::cout << "That is the same person." << std::endl;
        return;
    }

    int n = graph_.numVertices();

    int* parent = new int[n];
    int* dist = new int[n];

    bfs(start, parent, dist);

    if (dist[finish] == -1) {
        std::cout << a << " and " << b
                  << " are not connected." << std::endl;
    }
    else {
        int* path = new int[n];
        int length = 0;

        for (int v = finish; v != -1; v = parent[v]) {
            path[length] = v;
            length++;
        }

        std::cout << "Degrees of separation: "
                  << dist[finish] << std::endl;

        std::cout << "Path: ";

        for (int i = length - 1; i >= 0; i--) {
            std::cout << people_[path[i]]->getName();

            if (i > 0) {
                std::cout << " -> ";
            }
        }

        std::cout << std::endl;

        delete[] path;
    }

    delete[] parent;
    delete[] dist;
}

void Network::suggestFriends(const std::string& name) const {
    int person = indexOf(name);

    if (person == -1) {
        std::cout << "Error: " << name
                  << " is not in the network." << std::endl;
        return;
    }

    int n = graph_.numVertices();
    int* mutual = new int[n];

    for (int v = 0; v < n; v++) {
        mutual[v] = 0;
    }

    Node<int>* friendNode = graph_.neighbors(person);

    while (friendNode != nullptr) {
        int friendVertex = *friendNode->data;
        Node<int>* candidateNode =
            graph_.neighbors(friendVertex);

        while (candidateNode != nullptr) {
            int candidate = *candidateNode->data;

            if (candidate != person &&
                !graph_.hasEdge(person, candidate)) {
                mutual[candidate]++;
            }

            candidateNode = candidateNode->next;
        }

        friendNode = friendNode->next;
    }

    std::cout << "Friend suggestions for "
              << name << ":" << std::endl;

    bool found = false;

    for (int v = 0; v < n; v++) {
        if (mutual[v] > 0) {
            std::cout << "  "
                      << people_[v]->getName()
                      << " (" << mutual[v]
                      << " mutual)" << std::endl;

            found = true;
        }
    }

    if (!found) {
        std::cout << "  (none)" << std::endl;
    }

    delete[] mutual;
}

// ===================== GROUPS =====================

void Network::markGroup(int v,
                         int* group,
                         int groupNumber) const {
    group[v] = groupNumber;

    Node<int>* neighbor = graph_.neighbors(v);

    while (neighbor != nullptr) {
        int next = *neighbor->data;

        if (group[next] == 0) {
            markGroup(next, group, groupNumber);
        }

        neighbor = neighbor->next;
    }
}

void Network::friendGroups() const {
    int n = graph_.numVertices();
    int* group = new int[n];

    for (int v = 0; v < n; v++) {
        group[v] = 0;
    }

    int groupCount = 0;

    for (int v = 0; v < n; v++) {
        if (group[v] == 0) {
            groupCount++;
            markGroup(v, group, groupCount);
        }
    }

    std::cout << "Friend groups: "
              << groupCount << std::endl;

    for (int g = 1; g <= groupCount; g++) {
        int size = 0;

        for (int v = 0; v < n; v++) {
            if (group[v] == g) {
                size++;
            }
        }

        std::cout << "Group " << g
                  << " (" << size << "): ";

        bool first = true;

        for (int v = 0; v < n; v++) {
            if (group[v] == g) {
                if (!first) {
                    std::cout << ", ";
                }

                std::cout << people_[v]->getName();
                first = false;
            }
        }

        std::cout << std::endl;
    }

    delete[] group;
}

// ===================== STATS =====================

void Network::printStats() const {
    int n = graph_.numVertices();

    std::cout << "People: " << n << std::endl;
    std::cout << "Friendships: "
              << graph_.numEdges() << std::endl;

    int best = -1;

    for (int v = 0; v < n; v++) {
        if (best == -1 ||
            graph_.degree(v) > graph_.degree(best)) {
            best = v;
        }
    }

    if (best != -1) {
        std::cout << "Most friends: "
                  << *people_[best]
                  << " with "
                  << graph_.degree(best)
                  << std::endl;
    }

    std::cout << "Names in index: "
              << index_.size() << std::endl;
}

void Network::hashReport() const {
    std::cout << "Names: "
              << index_.size() << std::endl;

    std::cout << "Buckets: "
              << index_.bucket_count() << std::endl;

    std::cout << "Load factor: "
              << index_.load_factor() << std::endl;

    int longest = 0;

    for (unsigned int bucket = 0;
         bucket < index_.bucket_count();
         bucket++) {

        unsigned int chainSize =
            index_.bucket_size(bucket);

        if (chainSize > 0) {
            std::cout << "Bucket "
                      << bucket << ": ";

            for (unsigned int i = 0;
                 i < chainSize;
                 i++) {
                std::cout << "#";
                 }

            for (int v = 0;
                 v < graph_.numVertices();
                 v++) {

                std::string name =
                    people_[v]->getName();

                if (index_.bucket(name) == bucket) {
                    std::cout << " " << name;
                }
                 }

            std::cout << std::endl;

            if ((int)chainSize > longest) {
                longest = (int)chainSize;
            }
        }
         }

    std::cout << "Longest chain: "
              << longest << std::endl;
}