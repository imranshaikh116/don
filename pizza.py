v = int(input("Enter the number of vertices (locations) in the graph: "))
print("\n----------------------------------------------------\n")

graph = [[0 for _ in range(v)] for _ in range(v)]

for i in range(v):
    for j in range(v):
        if i == j:
            graph[i][j] = 0
            continue
        
        weight = int(input(f"Enter the time (weight) from {chr(i + 65)} to {chr(j + 65)}: "))
        graph[i][j] = weight

print("\n----------------------------------------------------\n")

MAX_TIME = 9223372036854775807 

def nearest_neighbor_tsp(graph, v, start_node=0):
    
    current_node = start_node
    
    route = [current_node] 
    
    unvisited = set(range(v)) 
    unvisited.remove(start_node)
    
    total_time = 0
    
    while unvisited:
        min_time = MAX_TIME 
        nearest_neighbor = -1
        
        for next_node in unvisited:
            time_to_next = graph[current_node][next_node]
            
            if time_to_next < min_time:
                min_time = time_to_next
                nearest_neighbor = next_node
                
        if nearest_neighbor != -1:
            total_time += min_time
            current_node = nearest_neighbor
            route.append(current_node)
            unvisited.remove(current_node)
        else:
            break

    time_back_to_shop = graph[current_node][start_node]
    total_time += time_back_to_shop
    route.append(start_node)
    
    return route, total_time


route, min_time = nearest_neighbor_tsp(graph, v, start_node=0)

route_labels = [chr(node + 65) for node in route]
route_str = " -> ".join(route_labels)

print("\n====================================================\n")
print("✅ **SOLUTION: Minimum Time Delivery Route (Nearest Neighbor)**")
print(f"**Starting Shop:** {route_labels[0]}")
print(f"**Delivery Route:** {route_str}")
print(f"**Minimum Total Delivery Time:** {min_time} units of time")
print("\n====================================================\n")