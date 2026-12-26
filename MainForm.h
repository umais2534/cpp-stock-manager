#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <msclr/marshal_cppstd.h>
#include <iomanip>

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace System::Collections::Generic;
using namespace msclr;

struct Stock {
    std::string symbol;
    double price;
    int quantity;
Stock(const std::string& sym, double pr, int qty) : symbol(sym), price(pr), quantity(qty) {}
};

// Global variables
std::map<std::string, std::vector<Stock>> userPortfolios;
std::map<std::string, std::string> userAccounts;
std::vector<Stock> availableStocks;
std::string currentUser;

// Utility functions
void loadUserAccounts() {
    std::ifstream file("users.txt");
    if (!file) return;

    std::string username, password;
    while (file >> username >> password) {
        userAccounts[username] = password;
    }
    file.close();
}

void saveUserAccounts() {
    std::ofstream file("users.txt");
    for (const auto& account : userAccounts) {
        file << account.first << " " << account.second << std::endl;
    }
    file.close();
}
void loadUserPortfolios() {
    std::ifstream file("portfolios.txt");
    if (!file) return;

    std::string username, symbol;
    double price;
    int quantity;
    while (file >> username >> symbol >> price >> quantity) {
        userPortfolios[username].emplace_back(symbol, price, quantity);
    }
    file.close();
}

void saveUserPortfolios() {
    std::ofstream file("portfolios.txt");
    for (const auto& portfolio : userPortfolios) {
        for (const auto& stock : portfolio.second) {
            file << portfolio.first << " " << stock.symbol << " " << stock.price << " " << stock.quantity << std::endl;
        }
    }
    file.close();
}

void loadStocksFromCSV() {
    std::ifstream file("stocks.csv");
    if (!file) {
        MessageBox::Show("Error: Unable to open stocks.csv file.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return;
 }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string symbol, priceStr, quantityStr;
        double price;
        int quantity;

        std::getline(ss, symbol, ',');
        std::getline(ss, priceStr, ',');
        std::getline(ss, quantityStr, ',');

        if (symbol.empty() || priceStr.empty() || quantityStr.empty()) continue;

        try {
            price = std::stod(priceStr);
            quantity = std::stoi(quantityStr);
        } catch (...) {
            continue;
        }

        availableStocks.emplace_back(symbol, price, quantity);
    }
    file.close();
}

namespace StockTradingApp {
 public ref class MainForm : public System::Windows::Forms::Form {
    public:
        MainForm() {
            InitializeComponent();
            srand(static_cast<unsigned>(time(0)));
            loadUserAccounts();
            loadUserPortfolios();
            loadStocksFromCSV();
        }

    protected:
        ~MainForm() {
            if (components) {
                delete components;
            }
        }

    private:
        System::Windows::Forms::ListBox^ stockListBox;
        System::Windows::Forms::Button^ buyStockButton;
        System::Windows::Forms::Button^ sellStockButton;
        System::Windows::Forms::Button^ viewPortfolioButton;
        System::Windows::Forms::Label^ titleLabel;
        System::Windows::Forms::TextBox^ usernameTextBox;
        System::Windows::Forms::TextBox^ passwordTextBox;
        System::Windows::Forms::Button^ loginButton;
        System::Windows::Forms::Button^ registerButton;
        System::ComponentModel::Container^ components;

    private:
void InitializeComponent(void) {
            this->stockListBox = gcnew System::Windows::Forms::ListBox();
            this->buyStockButton = gcnew System::Windows::Forms::Button();
            this->sellStockButton = gcnew System::Windows::Forms::Button();
            this->viewPortfolioButton = gcnew System::Windows::Forms::Button();
            this->titleLabel = gcnew System::Windows::Forms::Label();
            this->usernameTextBox = gcnew System::Windows::Forms::TextBox();
            this->passwordTextBox = gcnew System::Windows::Forms::TextBox();
            this->loginButton = gcnew System::Windows::Forms::Button();
            this->registerButton = gcnew System::Windows::Forms::Button();

            this->SuspendLayout();

            // Title Label
            this->titleLabel->Text = "Stock Trading App";
            this->titleLabel->Location = System::Drawing::Point(150, 10);
            this->titleLabel->Font = gcnew System::Drawing::Font("Arial", 14);
  // Username TextBox
            this->usernameTextBox->Location = System::Drawing::Point(50, 50);
            this->usernameTextBox->PlaceholderText = "Username";

            // Password TextBox
            this->passwordTextBox->Location = System::Drawing::Point(50, 80);
            this->passwordTextBox->PasswordChar = '*';
            this->passwordTextBox->PlaceholderText = "Password";

            // Login Button
            this->loginButton->Text = "Login";
            this->loginButton->Location = System::Drawing::Point(50, 110);
            this->loginButton->Click += gcnew System::EventHandler(this, &MainForm::OnLoginClick);

            // Register Button
            this->registerButton->Text = "Register";
            this->registerButton->Location = System::Drawing::Point(150, 110);
            this->registerButton->Click += gcnew System::EventHandler(this, &MainForm::OnRegisterClick);

            // Buy Stock Button
            this->buyStockButton->Text = "Buy Stock";
            this->buyStockButton->Location = System::Drawing::Point(50, 200);
/ Sell Stock Button
            this->sellStockButton->Text = "Sell Stock";
            this->sellStockButton->Location = System::Drawing::Point(150, 200);

            // View Portfolio Button
            this->viewPortfolioButton->Text = "View Portfolio";
            this->viewPortfolioButton->Location = System::Drawing::Point(250, 200);

            // Stock ListBox
            this->stockListBox->Location = System::Drawing::Point(50, 150);
            this->stockListBox->Size = System::Drawing::Size(250, 100);

            // Main Form
            this->ClientSize = System::Drawing::Size(400, 300);
            this->Controls->Add(this->titleLabel);
            this->Controls->Add(this->usernameTextBox);
            this->Controls->Add(this->passwordTextBox);
            this->Controls->Add(this->loginButton);
            this->Controls->Add(this->registerButton);
            this->Controls->Add(this->buyStockButton);
            this->Controls->Add(this->sellStockButton);
            this->Controls->Add(this->viewPortfolioButton);
            this->Controls->Add(this->stockListBox);
            this->Name = "MainForm";
            this->Text = "Stock Trading App";
            this->ResumeLayout(false);
        }
 void OnLoginClick(System::Object^ sender, System::EventArgs^ e) {
            std::string username = marshal_as<std::string>(this->usernameTextBox->Text);
            std::string password = marshal_as<std::string>(this->passwordTextBox->Text);

            if (userAccounts.find(username) != userAccounts.end() && userAccounts[username] == password) {
                MessageBox::Show("Login successful!", "Info", MessageBoxButtons::OK, MessageBoxIcon::Information);
                currentUser = username;
            } else {
                MessageBox::Show("Invalid credentials.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void OnRegisterClick(System::Object^ sender, System::EventArgs^ e) {
            std::string username = marshal_as<std::string>(this->usernameTextBox->Text);
            std::string password = marshal_as<std::string>(this->passwordTextBox->Text);

            if (userAccounts.find(username) == userAccounts.end()) {
                userAccounts[username] = password;
                saveUserAccounts();
                MessageBox::Show("Registration successful!", "Info", MessageBoxButtons::OK, MessageBoxIcon::Information);
            } else {
                MessageBox::Show("Username already exists.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
  }
        }
    };
}