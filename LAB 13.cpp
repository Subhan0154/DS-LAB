#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <stack>
#include <algorithm>
#include <climits>

using namespace std;

class Graph
{
private:

    int V;
    vector<string> names;

    vector<vector<pair<int, int>>> adj;

    vector<vector<int>> matrix;

public:

    // Constructor
    Graph(vector<string> vertices)
    {
        names = vertices;
        V = names.size();

        adj.resize(V);
        matrix.resize(V, vector<int>(V, 0));
    }

    // Add Edge
    void addEdge(int u, int v, int weight = 1, bool directed = false)
    {
        adj[u].push_back({v, weight});
        matrix[u][v] = 1;

        if (!directed)
        {
            adj[v].push_back({u, weight});
            matrix[v][u] = 1;
        }
    }

    // Display Adjacency List
    void displayList()
    {
        for (int i = 0; i < V; i++)
        {
            cout << names[i] << " -> ";

            for (auto edge : adj[i])
            {
                cout << names[edge.first] << " ";
            }

            cout << endl;
        }
    }

    // Display Adjacency Matrix
    void displayMatrix()
    {
        cout << "    ";

        for (int i = 0; i < V; i++)
            cout << names[i] << " ";

        cout << endl;

        for (int i = 0; i < V; i++)
        {
            cout << names[i] << "   ";

            for (int j = 0; j < V; j++)
            {
                cout << matrix[i][j] << " ";
            }

            cout << endl;
        }
    }

    // DFS Recursive Function
    void dfsHelper(int node, vector<bool>& visited)
    {
        visited[node] = true;

        cout << names[node] << " ";

        for (auto edge : adj[node])
        {
            int next = edge.first;

            if (!visited[next])
            {
                dfsHelper(next, visited);
            }
        }
    }

    // DFS
    void DFS(int start)
    {
        vector<bool> visited(V, false);

        cout << "DFS Traversal: ";

        dfsHelper(start, visited);

        cout << endl;
    }

    // BFS
    void BFS(int start)
    {
        vector<bool> visited(V, false);

        queue<int> q;

        visited[start] = true;

        q.push(start);

        cout << "BFS Traversal: ";

        while (!q.empty())
        {
            int node = q.front();

            q.pop();

            cout << names[node] << " ";

            for (auto edge : adj[node])
            {
                int next = edge.first;

                if (!visited[next])
                {
                    visited[next] = true;

                    q.push(next);
                }
            }
        }

        cout << endl;
    }

    // Check Connected Graph
    bool isConnected()
    {
        vector<bool> visited(V, false);

        dfsHelper(0, visited);

        for (int i = 0; i < V; i++)
        {
            if (!visited[i])
                return false;
        }

        return true;
    }

    // Connected Components
    void connectedComponents()
    {
        vector<bool> visited(V, false);

        int count = 0;

        for (int i = 0; i < V; i++)
        {
            if (!visited[i])
            {
                count++;

                cout << "Group " << count << ": ";

                dfsHelper(i, visited);

                cout << endl;
            }
        }

        cout << "Total Components: " << count << endl;
    }

    // Topological Sorting (Kahn's Algorithm)
    void topologicalSort()
    {
        vector<int> indegree(V, 0);

        for (int i = 0; i < V; i++)
        {
            for (auto edge : adj[i])
            {
                indegree[edge.first]++;
            }
        }

        queue<int> q;

        for (int i = 0; i < V; i++)
        {
            if (indegree[i] == 0)
                q.push(i);
        }

        cout << "Topological Order: ";

        int count = 0;

        while (!q.empty())
        {
            int node = q.front();

            q.pop();

            cout << names[node] << " ";

            count++;

            for (auto edge : adj[node])
            {
                int next = edge.first;

                indegree[next]--;

                if (indegree[next] == 0)
                    q.push(next);
            }
        }

        if (count != V)
            cout << "\nGraph contains a cycle!";

        cout << endl;
    }

    // BFS Shortest Path
    void shortestPathBFS(int start, int destination)
    {
        vector<int> parent(V, -1);

        vector<bool> visited(V, false);

        queue<int> q;

        q.push(start);

        visited[start] = true;

        while (!q.empty())
        {
            int node = q.front();

            q.pop();

            for (auto edge : adj[node])
            {
                int next = edge.first;

                if (!visited[next])
                {
                    visited[next] = true;

                    parent[next] = node;

                    q.push(next);
                }
            }
        }

        if (!visited[destination])
        {
            cout << "No path found!" << endl;
            return;
        }

        vector<int> path;

        int current = destination;

        while (current != -1)
        {
            path.push_back(current);

            current = parent[current];
        }

        reverse(path.begin(), path.end());

        cout << "Shortest Route: ";

        for (int node : path)
        {
            cout << names[node] << " ";
        }

        cout << "\nTotal Roads: " << path.size() - 1 << endl;
    }

    // Dijkstra's Algorithm
    void dijkstra(int start, int destination)
    {
        vector<int> dist(V, INT_MAX);

        vector<int> parent(V, -1);

        priority_queue<
            pair<int, int>,
            vector<pair<int, int>>,
            greater<pair<int, int>>
        > pq;

        dist[start] = 0;

        pq.push({0, start});

        while (!pq.empty())
        {
            int distance = pq.top().first;

            int node = pq.top().second;

            pq.pop();

            if (distance > dist[node])
                continue;

            for (auto edge : adj[node])
            {
                int next = edge.first;

                int weight = edge.second;

                if (dist[node] != INT_MAX &&
                    dist[node] + weight < dist[next])
                {
                    dist[next] = dist[node] + weight;

                    parent[next] = node;

                    pq.push({dist[next], next});
                }
            }
        }

        if (dist[destination] == INT_MAX)
        {
            cout << "No route found!" << endl;
            return;
        }

        vector<int> path;

        int current = destination;

        while (current != -1)
        {
            path.push_back(current);

            current = parent[current];
        }

        reverse(path.begin(), path.end());

        cout << "Shortest Route: ";

        for (int node : path)
        {
            cout << names[node] << " ";
        }

        cout << "\nTotal Distance: " << dist[destination]
             << " km" << endl;
    }
};


int main()
{
    // TASK 1: Social Media Friendship Network

    cout << "\n===== TASK 1 =====\n";

    Graph g1({"Ali", "Ahmed", "Subhan", "Hamza", "Usman"});

    g1.addEdge(0, 1);
    g1.addEdge(0, 2);
    g1.addEdge(1, 3);
    g1.addEdge(2, 4);

    g1.displayList();


    // TASK 2: University Campus Road Network

    cout << "\n===== TASK 2 =====\n";

    Graph g2({"Library", "Cafeteria", "Lab", "Admin", "Hostel"});

    g2.addEdge(0, 1);
    g2.addEdge(0, 2);
    g2.addEdge(1, 3);
    g2.addEdge(2, 4);

    g2.displayList();


    // TASK 3: Computer Network Using Adjacency Matrix

    cout << "\n===== TASK 3 =====\n";

    Graph g3({"PC1", "PC2", "PC3", "PC4"});

    g3.addEdge(0, 1);
    g3.addEdge(0, 2);
    g3.addEdge(1, 3);

    g3.displayMatrix();


    // TASK 4: City Road Network Using Adjacency List

    cout << "\n===== TASK 4 =====\n";

    Graph g4({"Islamabad", "Lahore", "Karachi", "Peshawar", "Quetta"});

    g4.addEdge(0, 1);
    g4.addEdge(0, 3);
    g4.addEdge(1, 2);
    g4.addEdge(2, 4);

    g4.displayList();


    // TASK 5: University Building Connectivity

    cout << "\n===== TASK 5 =====\n";

    Graph g5({"Block A", "Block B", "Block C", "Block D", "Block E"});

    g5.addEdge(0, 1);
    g5.addEdge(1, 2);
    g5.addEdge(2, 3);
    g5.addEdge(3, 4);

    if (g5.isConnected())
        cout << "Graph is Connected";
    else
        cout << "Graph is Disconnected";

    cout << endl;


    // TASK 6: Internet Network Connectivity

    cout << "\n===== TASK 6 =====\n";

    Graph g6({"Router1", "Router2", "Router3",
              "Router4", "Router5", "Router6"});

    g6.addEdge(0, 1);
    g6.addEdge(1, 2);
    g6.addEdge(2, 3);
    g6.addEdge(3, 4);
    g6.addEdge(4, 5);

    if (g6.isConnected())
        cout << "All Routers are Connected";
    else
        cout << "Routers are Disconnected";

    cout << endl;


    // TASK 7: Separate Social Groups

    cout << "\n===== TASK 7 =====\n";

    Graph g7({"Ali", "Ahmed", "Subhan", "Hamza",
              "Usman", "Bilal", "Zain", "Hassan"});

    g7.addEdge(0, 1);
    g7.addEdge(1, 2);

    g7.addEdge(3, 4);
    g7.addEdge(4, 5);

    g7.addEdge(6, 7);

    g7.connectedComponents();


    // TASK 8: City Transportation Networks

    cout << "\n===== TASK 8 =====\n";

    Graph g8({"City A", "City B", "City C", "City D",
              "City E", "City F", "City G"});

    g8.addEdge(0, 1);
    g8.addEdge(1, 2);

    g8.addEdge(3, 4);

    g8.addEdge(5, 6);

    g8.connectedComponents();


    // TASK 9: Exploring a University Campus (DFS)

    cout << "\n===== TASK 9 =====\n";

    Graph g9({"Library", "Lab", "Admin", "Hostel",
              "Cafeteria", "Mosque", "Ground"});

    g9.addEdge(0, 1);
    g9.addEdge(0, 2);
    g9.addEdge(1, 3);
    g9.addEdge(1, 4);
    g9.addEdge(2, 5);
    g9.addEdge(5, 6);

    g9.DFS(0);


    // TASK 10: Exploring a Computer Network (DFS)

    cout << "\n===== TASK 10 =====\n";

    Graph g10({"PC1", "PC2", "PC3", "PC4", "PC5", "PC6"});

    g10.addEdge(0, 1);
    g10.addEdge(0, 2);
    g10.addEdge(1, 3);
    g10.addEdge(2, 4);
    g10.addEdge(4, 5);

    g10.DFS(0);


    // TASK 11: Finding Friends at Different Levels (BFS)

    cout << "\n===== TASK 11 =====\n";

    Graph g11({"Ali", "Ahmed", "Subhan", "Hamza",
               "Usman", "Bilal", "Zain"});

    g11.addEdge(0, 1);
    g11.addEdge(0, 2);
    g11.addEdge(1, 3);
    g11.addEdge(1, 4);
    g11.addEdge(2, 5);
    g11.addEdge(5, 6);

    g11.BFS(0);


    // TASK 12: Hospital Department Navigation (BFS)

    cout << "\n===== TASK 12 =====\n";

    Graph g12({"Reception", "Emergency", "Pharmacy",
               "Surgery", "ICU", "Radiology", "Ward"});

    g12.addEdge(0, 1);
    g12.addEdge(0, 2);
    g12.addEdge(1, 3);
    g12.addEdge(1, 4);
    g12.addEdge(2, 5);
    g12.addEdge(3, 6);

    g12.BFS(0);


    // TASK 13: Software Development Dependencies (DAG)

    cout << "\n===== TASK 13 =====\n";

    Graph g13({"Task0", "Task1", "Task2",
               "Task3", "Task4", "Task5"});

    g13.addEdge(0, 1, 1, true);
    g13.addEdge(0, 2, 1, true);
    g13.addEdge(1, 3, 1, true);
    g13.addEdge(2, 3, 1, true);
    g13.addEdge(3, 4, 1, true);
    g13.addEdge(3, 5, 1, true);

    g13.displayList();


    // TASK 14: University Course Prerequisites

    cout << "\n===== TASK 14 =====\n";

    Graph g14({"Course0", "Course1", "Course2",
               "Course3", "Course4", "Course5"});

    g14.addEdge(0, 2, 1, true);
    g14.addEdge(1, 2, 1, true);
    g14.addEdge(2, 3, 1, true);
    g14.addEdge(2, 4, 1, true);
    g14.addEdge(3, 5, 1, true);

    g14.topologicalSort();


    // TASK 15: Shortest Route Using BFS

    cout << "\n===== TASK 15 =====\n";

    Graph g15({"Main Gate", "Building 1", "Building 2",
               "Building 3", "Building 4", "CS Department"});

    g15.addEdge(0, 1);
    g15.addEdge(0, 2);
    g15.addEdge(1, 3);
    g15.addEdge(2, 3);
    g15.addEdge(3, 4);
    g15.addEdge(4, 5);

    g15.shortestPathBFS(0, 5);


    // TASK 16: City Transportation Using Dijkstra

    cout << "\n===== TASK 16 =====\n";

    Graph g16({"City A", "City B", "City C", "City D", "City E"});

    g16.addEdge(0, 1, 4);
    g16.addEdge(0, 2, 2);
    g16.addEdge(1, 2, 1);
    g16.addEdge(1, 3, 5);
    g16.addEdge(2, 3, 8);
    g16.addEdge(2, 4, 10);
    g16.addEdge(3, 4, 2);

    g16.dijkstra(0, 4);


    // TASK 17: Hospital Ambulance Route Using Dijkstra

    cout << "\n===== TASK 17 =====\n";

    Graph g17({"Main Gate", "Location 1", "Location 2",
               "Location 3", "Location 4", "Emergency Ward"});

    g17.addEdge(0, 1, 5);
    g17.addEdge(0, 2, 3);
    g17.addEdge(1, 2, 2);
    g17.addEdge(1, 3, 6);
    g17.addEdge(2, 4, 4);
    g17.addEdge(3, 4, 2);
    g17.addEdge(3, 5, 5);
    g17.addEdge(4, 5, 3);

    g17.dijkstra(0, 5);


    return 0;
}
