#pragma once
#include "Node.h"

class Graph {
private:
    Node<int>** adj_;
    int capacity_;
    int numVertices_;
    int numEdges_;

public:
    Graph(int capacity)
        : adj_(nullptr),
          capacity_(capacity),
          numVertices_(0),
          numEdges_(0) {
        adj_ = new Node<int>*[capacity_];

        for (int i = 0; i < capacity_; i++) {
            adj_[i] = nullptr;
        }
    }

    ~Graph() {
        for (int v = 0; v < capacity_; v++) {
            Node<int>* current = adj_[v];

            while (current != nullptr) {
                Node<int>* doomed = current;
                current = current->next;

                delete doomed->data;
                delete doomed;
            }
        }

        delete[] adj_;
    }

    int addVertex() {
        if (numVertices_ == capacity_) {
            return -1;
        }

        numVertices_++;
        return numVertices_ - 1;
    }

    bool hasEdge(int a, int b) const {
        if (a < 0 || a >= numVertices_ ||
            b < 0 || b >= numVertices_) {
            return false;
        }

        Node<int>* current = adj_[a];

        while (current != nullptr) {
            if (*current->data == b) {
                return true;
            }

            current = current->next;
        }

        return false;
    }

    bool addEdge(int a, int b) {
        if (a < 0 || a >= numVertices_ ||
            b < 0 || b >= numVertices_ ||
            a == b ||
            hasEdge(a, b)) {
            return false;
        }

        Node<int>* aNeighbor = new Node<int>(new int(b));
        aNeighbor->next = adj_[a];
        adj_[a] = aNeighbor;

        Node<int>* bNeighbor = new Node<int>(new int(a));
        bNeighbor->next = adj_[b];
        adj_[b] = bNeighbor;

        numEdges_++;
        return true;
    }

    int degree(int v) const {
        if (v < 0 || v >= numVertices_) {
            return 0;
        }

        int count = 0;
        Node<int>* current = adj_[v];

        while (current != nullptr) {
            count++;
            current = current->next;
        }

        return count;
    }

    Node<int>* neighbors(int v) const {
        return adj_[v];
    }

    int numVertices() const {
        return numVertices_;
    }

    int numEdges() const {
        return numEdges_;
    }
};