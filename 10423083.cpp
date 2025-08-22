#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <string>
#include <sstream>
#include <climits>

using namespace std;

struct Edge
{
    string to;
    int weight;
};

struct State
{
    string vertex;
    int time;
    vector<string> path;
};

map<string, vector<Edge>> graph;
map<string, int> cycle_times;
vector<State> heap_data;

void heap_push_up(int index)
{
    if (index <= 0)
        return;
    int parent = (index - 1) / 2;
    if (heap_data[index].time < heap_data[parent].time)
    {
        State temp = heap_data[index];
        heap_data[index] = heap_data[parent];
        heap_data[parent] = temp;
        heap_push_up(parent);
    }
}

void heap_push_down(int index)
{
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    int smallest = index;

    if (left < heap_data.size() && heap_data[left].time < heap_data[smallest].time)
    {
        smallest = left;
    }
    if (right < heap_data.size() && heap_data[right].time < heap_data[smallest].time)
    {
        smallest = right;
    }

    if (smallest != index)
    {
        State temp = heap_data[index];
        heap_data[index] = heap_data[smallest];
        heap_data[smallest] = temp;
        heap_push_down(smallest);
    }
}

void heap_push(const State &state)
{
    heap_data.push_back(state);
    heap_push_up(heap_data.size() - 1);
}

State heap_top()
{
    return heap_data[0];
}

void heap_pop()
{
    if (heap_data.empty())
        return;
    heap_data[0] = heap_data[heap_data.size() - 1];
    heap_data.pop_back();
    if (!heap_data.empty())
    {
        heap_push_down(0);
    }
}

bool heap_empty()
{
    return heap_data.empty();
}

void clear_heap()
{
    heap_data.clear();
}

void add_vertex(const string &vertex, int cycle_time)
{
    cycle_times[vertex] = cycle_time;
    if (graph.find(vertex) == graph.end())
    {
        graph[vertex] = vector<Edge>();
    }
}

void add_edge(const string &from, const string &to, int weight)
{
    Edge edge1, edge2;
    edge1.to = to;
    edge1.weight = weight;
    edge2.to = from;
    edge2.weight = weight;

    graph[from].push_back(edge1);
    graph[to].push_back(edge2);
}

int calculate_wait_time(int arrival_time, int cycle_time)
{
    if (arrival_time % cycle_time == 0)
    {
        return 0;
    }
    return cycle_time - (arrival_time % cycle_time);
}

pair<int, vector<string>> find_shortest_path(const string &start, const string &end)
{
    clear_heap();
    map<string, int> best_distance;

    for (map<string, int>::iterator it = cycle_times.begin(); it != cycle_times.end(); ++it)
    {
        best_distance[it->first] = INT_MAX;
    }
    best_distance[start] = 0;

    State initial_state;
    initial_state.vertex = start;
    initial_state.time = 0;
    initial_state.path.push_back(start);
    heap_push(initial_state);

    while (!heap_empty())
    {
        State current = heap_top();
        heap_pop();

        if (current.vertex == end)
        {
            return make_pair(current.time, current.path);
        }

        if (current.time > best_distance[current.vertex])
        {
            continue;
        }

        int departure_time = current.time;
        if (current.vertex != start)
        {
            int wait_time = calculate_wait_time(current.time, cycle_times[current.vertex]);
            departure_time = current.time + wait_time;
        }

        vector<Edge> &neighbors = graph[current.vertex];
        for (int i = 0; i < neighbors.size(); i++)
        {
            Edge &edge = neighbors[i];
            int arrival_time = departure_time + edge.weight;

            if (arrival_time < best_distance[edge.to])
            {
                best_distance[edge.to] = arrival_time;
                State next_state;
                next_state.vertex = edge.to;
                next_state.time = arrival_time;
                next_state.path = current.path;
                next_state.path.push_back(edge.to);

                heap_push(next_state);
            }
        }
    }

    vector<string> empty_path;
    return make_pair(-1, empty_path);
}

void clear_graph()
{
    graph.clear();
    cycle_times.clear();
}

vector<string> split_string(const string &str, char delimiter)
{
    vector<string> tokens;
    stringstream ss(str);
    string token;

    while (getline(ss, token, delimiter))
    {
        while (!token.empty() && (token[0] == ' ' || token[0] == '\t'))
        {
            token.erase(0, 1);
        }
        while (!token.empty() && (token[token.length() - 1] == ' ' || token[token.length() - 1] == '\t'))
        {
            token.erase(token.length() - 1, 1);
        }
        tokens.push_back(token);
    }

    return tokens;
}

int string_to_int(const string &str)
{
    int result = 0;
    int sign = 1;
    int i = 0;

    if (str[0] == '-')
    {
        sign = -1;
        i = 1;
    }
    else if (str[0] == '+')
    {
        i = 1;
    }

    for (; i < str.length(); i++)
    {
        if (str[i] >= '0' && str[i] <= '9')
        {
            result = result * 10 + (str[i] - '0');
        }
    }

    return result * sign;
}

bool is_number_string(const string &str)
{
    if (str.empty())
        return false;

    int start = 0;
    if (str[0] == '+' || str[0] == '-')
    {
        start = 1;
    }

    for (int i = start; i < str.length(); i++)
    {
        if (str[i] < '0' || str[i] > '9')
        {
            if (str[i] != ' ' && str[i] != '\t')
            {
                return false;
            }
        }
    }
    return true;
}

void process_input_file(const string &input_filename, const string &output_filename)
{
    ifstream input_file(input_filename.c_str());
    ofstream output_file(output_filename.c_str());

    if (!input_file.is_open())
    {
        cerr << "Cannot open input file " << input_filename << endl;
        return;
    }

    if (!output_file.is_open())
    {
        cerr << "Cannot open output file " << output_filename << endl;
        return;
    }

    vector<string> all_lines;
    string line;
    while (getline(input_file, line))
    {
        all_lines.push_back(line);
    }

    if (all_lines.empty())
        return;

    int num_graphs = string_to_int(all_lines[0]);
    int line_idx = 1;

    for (int graph_idx = 0; graph_idx < num_graphs; graph_idx++)
    {
        clear_graph();

        int num_vertices = string_to_int(all_lines[line_idx]);
        line_idx++;

        for (int i = 0; i < num_vertices; i++)
        {
            vector<string> parts = split_string(all_lines[line_idx], ',');
            string vertex = parts[0];
            int cycle_time = string_to_int(parts[1]);
            add_vertex(vertex, cycle_time);
            line_idx++;
        }

        while (line_idx < all_lines.size())
        {
            string current_line = all_lines[line_idx];
            if (current_line.empty())
            {
                line_idx++;
                continue;
            }

            string trimmed_line = current_line;
            while (!trimmed_line.empty() && (trimmed_line[0] == ' ' || trimmed_line[0] == '\t'))
            {
                trimmed_line.erase(0, 1);
            }
            while (!trimmed_line.empty() && (trimmed_line[trimmed_line.length() - 1] == ' ' || trimmed_line[trimmed_line.length() - 1] == '\t'))
            {
                trimmed_line.erase(trimmed_line.length() - 1, 1);
            }

            if (is_number_string(trimmed_line) && graph_idx < num_graphs - 1)
            {
                break;
            }

            vector<string> parts = split_string(current_line, ',');
            if (parts.size() == 3)
            {
                string from = parts[0];
                string to = parts[1];
                int weight = string_to_int(parts[2]);
                add_edge(from, to, weight);
            }
            line_idx++;
        }
        pair<int, vector<string>> result = find_shortest_path("A", "G");

        output_file << result.first << endl;
        cout << result.first << endl;

        for (int i = 0; i < result.second.size(); i++)
        {
            if (i > 0)
            {
                output_file << " ";
                cout << " ";
            }
            output_file << result.second[i];
            cout << result.second[i];
        }
        output_file << endl;
        cout << endl;
    }

    input_file.close();
    output_file.close();
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        cerr << "Usage: " << argv[0] << " <input_file> <output_file>" << endl;
        return 1;
    }

    string input_filename = argv[1];
    string output_filename = argv[2];

    process_input_file(input_filename, output_filename);

    return 0;
}