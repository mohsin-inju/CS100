#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <fstream> 
#include <sstream> 

using namespace std;

// --- SFML Configuration & Globals ---
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const string FONT_PATH = "arial.ttf"; // You must provide this file!
const sf::Color BG_COLOR = sf::Color(40, 40, 50); // Dark Blue-Gray background

// Application States
enum AppState {
    STATE_LOGIN,
    STATE_MAIN_MENU,
    STATE_CREATE_TASK,
    STATE_EXIT
};

AppState current_state = STATE_LOGIN;
int task_counter = 0; 
string status_message = "Enter 1 (Login) or 5 (Exit).";
string current_input_buffer = ""; // Holds keyboard input

// --- Task Structure & Credentials (Copied from your code) ---
struct Task {
    int id;
    string name;
    string description;
    string priority;
    string due_date;
    string category;
    string status;
    bool archived_status = false;
    string to_csv() const { 
        return to_string(id) + "," + name + ",...," + priority + "," + due_date + "," + category + "," + status + "," + (archived_status ? "1" : "0");
    }
};

const string USER_NAME = "admin";
const string USER_PWD = "1234";

// --- SFML Objects (Declared globally for easy access) ---
sf::Font font;
vector<Task> tasks;

// --- SFML Helper Functions ---

// Function to draw any text easily
void draw_text(sf::RenderWindow& window, const string& text, float x, float y, int size = 16, sf::Color color = sf::Color::White) {
    sf::Text t;
    t.setFont(font);
    t.setString(text);
    t.setCharacterSize(size);
    t.setFillColor(color);
    t.setPosition(x, y);
    window.draw(t);
}

// Function to draw a clickable button
bool draw_button(sf::RenderWindow& window, float x, float y, float width, float height, const string& text) {
    sf::RectangleShape button(sf::Vector2f(width, height));
    button.setPosition(x, y);
    button.setFillColor(sf::Color(80, 80, 100)); // Standard button color
    button.setOutlineThickness(2);
    button.setOutlineColor(sf::Color::Cyan);

    // Check if the mouse is hovering over the button
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    if (button.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
        button.setFillColor(sf::Color(100, 100, 150)); // Highlight color
    }
    
    window.draw(button);
    
    // Draw text centered on the button
    sf::Text t;
    t.setFont(font);
    t.setString(text);
    t.setCharacterSize(16);
    t.setFillColor(sf::Color::White);
    
    // Calculate center position
    sf::FloatRect textRect = t.getLocalBounds();
    t.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
    t.setPosition(x + width / 2.0f, y + height / 2.0f);
    window.draw(t);

    // Return true if the button was clicked
    return button.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)) && sf::Mouse::isButtonPressed(sf::Mouse::Left);
}


// --- File Handling Functions (Simplified) ---

// Loads tasks from the file into the global vector
void load_tasks_from_file(string filename){
    ifstream inputFile(filename);
    if (!inputFile.is_open()) return;
    
    tasks.clear(); // Clear old list
    string record;
    task_counter = 0;
    while(getline(inputFile, record)){
        Task t;
        stringstream ss(record);
        string field;
        
        // Simplified CSV parsing
        if(getline(ss,field,',')) t.id = stoi(field);
        if(getline(ss,field,',')) t.name = field;
        
        // Since we are skipping detailed fields in this simple GUI
        // we advance the stream past Description, Priority, Due Date, Category, Status, Archive
        for(int i=0; i<6; ++i) getline(ss, field, ',');
        
        // Final Status read for display (assuming it's still in the CSV row)
        if(getline(ss, field, ',')) t.status = field; 

        tasks.push_back(t);
        if (t.id > task_counter) {
            task_counter = t.id;
        }
    }
    inputFile.close();
}

// Rewrites the task file (used for saving new tasks)
void writing_to_file(const Task &obj) {
    ofstream outFile("tasks.txt", ios::app);
    if (outFile.is_open()) {
        outFile << obj.to_csv() << "\n";
        outFile.close();
    }
}


// --- Main SFML GUI Loop ---
int main() {
    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Beginner SFML To-Do List GUI", sf::Style::Close);
    window.setKeyRepeatEnabled(false); 
    
    // Check and load font
    if (!font.loadFromFile(FONT_PATH)) {
        cerr << "ERROR: Cannot find font 'arial.ttf'. Please check file location!\n";
        return -1;
    }
    
    // Initial Load
    load_tasks_from_file("tasks.txt");

    // --- MAIN LOOP ---
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                current_state = STATE_EXIT;

            // Handle typing input (only for the login/create fields)
            if (event.type == sf::Event::TextEntered) {
                if (event.text.unicode == '\b') { // Backspace
                    if (!current_input_buffer.empty()) current_input_buffer.pop_back();
                } else if (event.text.unicode < 128 && event.text.unicode != '\r' && event.text.unicode != '\n') { 
                    current_input_buffer += static_cast<char>(event.text.unicode);
                }
            }
            
            // Handle Mouse Click (for buttons)
            if (event.type == sf::Event::MouseButtonPressed) {
                if (current_state == STATE_MAIN_MENU) {
                    if (draw_button(window, 50, 100, 200, 40, "1. New Task")) {
                        current_state = STATE_CREATE_TASK;
                        status_message = "Enter the name of your new task.";
                    } else if (draw_button(window, 50, 160, 200, 40, "5. Exit App")) {
                        current_state = STATE_EXIT;
                    } 
                    // Other menu options (2, 3, 4) are just placeholders in this simple GUI.
                } else if (current_state == STATE_LOGIN) {
                    if (draw_button(window, 300, 400, 200, 40, "1. LOGIN")) {
                        // Check if input buffer matches password (since we skipped username)
                        if (current_input_buffer == USER_PWD) { 
                             current_state = STATE_MAIN_MENU;
                             status_message = "Login successful! Welcome, admin.";
                             current_input_buffer = "";
                        } else {
                            status_message = "Invalid password. Try '1234'.";
                            current_input_buffer = "";
                        }
                    }
                }
            }
            
            // Handle Enter key for quick text submission
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
                if (current_state == STATE_CREATE_TASK) {
                    if (!current_input_buffer.empty()) {
                        task_counter++;
                        Task t;
                        t.id = task_counter;
                        t.name = current_input_buffer;
                        t.description = "GUI created task.";
                        t.priority = "medium";
                        t.due_date = "01-01-25";
                        t.category = "work";
                        t.status = "pending";
                        
                        writing_to_file(t); // Save
                        load_tasks_from_file("tasks.txt"); // Reload list
                        status_message = "Task '" + t.name + "' created!";
                        current_input_buffer = "";
                        current_state = STATE_MAIN_MENU;
                    } else {
                        status_message = "Please enter a task name.";
                    }
                }
            }
        }
        
        // --- Drawing ---
        window.clear(BG_COLOR); 
        
        if (current_state == STATE_EXIT) {
            window.close();
            break;
        }

        // --- Draw State Screens ---
        if (current_state == STATE_LOGIN) {
            draw_text(window, "TO DO LIST APP - LOGIN", WINDOW_WIDTH / 2 - 150, 100, 30, sf::Color::Yellow);
            draw_text(window, "USERNAME: admin", 300, 200);
            draw_text(window, "PASSWORD: ", 300, 250);
            
            // Draw input box for password
            draw_text(window, current_input_buffer + "_", 450, 250);
            
            draw_button(window, 300, 400, 200, 40, "1. LOGIN");

        } else if (current_state == STATE_MAIN_MENU) {
            draw_text(window, "MAIN MENU", 50, 20, 24, sf::Color::White);
            
            // Draw Task List (Right Side)
            draw_text(window, "YOUR TASKS:", 300, 100, 20, sf::Color::Cyan);
            float task_y = 130;
            if (tasks.empty()) {
                draw_text(window, "No tasks here! Add one.", 300, task_1);
            } else {
                for (const auto& t : tasks) {
                    sf::Color color = (t.status == "completed") ? sf::Color(100, 255, 100) : sf::Color::White;
                    string display = "[" + to_string(t.id) + "] " + t.name + " (" + t.status + ")";
                    draw_text(window, display, 300, task_y, 16, color);
                    task_y += 25;
                }
            }
            
            // Draw Buttons (Left Side) - Mouse click handled above
            draw_button(window, 50, 100, 200, 40, "1. New Task");
            draw_button(window, 50, 160, 200, 40, "2. Edit (Simple)");
            draw_button(window, 50, 220, 200, 40, "3. Archive (Simple)");
            draw_button(window, 50, 280, 200, 40, "4. Delete (Simple)");
            draw_button(window, 50, 340, 200, 40, "5. Exit App");

        } else if (current_state == STATE_CREATE_TASK) {
            draw_text(window, "CREATE TASK: Enter Name Below", 100, 100, 20, sf::Color::Yellow);
            
            draw_text(window, "Name:", 100, 200);
            draw_text(window, current_input_buffer + "_", 200, 200, 18);
            
            draw_text(window, "Press ENTER to save.", 100, 300, 16, sf::Color::Cyan);
        }

        // --- Draw Status Bar ---
        draw_text(window, "Status: " + status_message, 10, WINDOW_HEIGHT - 30, 14, sf::Color::Yellow);

        window.display();
    }

    return 0;
}