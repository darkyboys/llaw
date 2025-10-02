/*
 * Copyright (c) ghgltggamer 2025
 * Written by ghgltggamer
 * Licensed under the MIT License
 * Checkout the README.md for more information about the project
 * LLAW - Open Linux Local Ai Wrapper Around LLama.cpp
*/

// Standard Libraries
#include <algorithm>
#include <chrono>
#include <csignal>
#include <cstddef>
#include <iostream>
#include <fstream>
#include <ratio>
#include <string>
#include <thread>

// Linux Headers
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// Local libraries
#include <htmlui/HTMLUI.h>
#include <llaw-ui/llaw-ui.hh>
#include <casci/casci.hh>
#include <linuxtools/linuxtools.hh>
#include <hell6.99mo/lib/cxx/Model0/ModelO-HELL6.99.hh>

int main(){
    // Convert the CASCI Data back to the
    CASCI Casci_Ui_Html_Data (llaw::ui); 
    std::string ui_html_code = Casci_Ui_Html_Data.decrypt("0");

    std::string output_file_directory_path = linuxtools::get_home_directory() + "/.config/llaw/";
    std::cout << output_file_directory_path<<"\n";
    std::system (std::string ("mkdir -p " + output_file_directory_path).c_str());
    std::string output_file_path = output_file_directory_path + "/output.txt";
    std::string input_file_path = output_file_directory_path + "/input.txt";
    std::string settings_file_path = output_file_directory_path + "/settings.cfg";
    std::string ai_response; // ai response storer
    // std::string salty_string = "XNO392SDA"; // just to detect the engine response
    pid_t llama_cli_response_generator_pid;

    // Ai Brain Manager
    std::string user_name = "Annonymous",
                model_path = "../model/model.gguf",
                user_bio = "Annonymous",
                user_gender = "Annonymous",
                user_origin = "Annonymous",
                user_hobies = "Annonymous",
                ai_type = "Casual",
                ai_gender = "Female",
                ai_name = "Open Linux Local Ai",
                shell = "/bin/bash",
                ai_author = "Author is unknown because it depends on the model",
                llaw_prompts = "you are running on Open Linux Local Ai Wrapper Around Llama.cpp (LLAW) which is giving you this behaviour, And the (LLAW) is an open source project under MIT License made by darkyboys/ghgltggamer but now is managed by the Open Source Community, Github repository is : https://github.com/darkyboys/llaw and this chat is completely private and stored in the RAM , And no one can see you and your client so feel free to talk.";

    int memory_size = 16000,
        context_window_size = 4000; 

    std::string k_konstant_string = "<<SYS>>This is a system prompt by the LLAW C++ Runtime, This section will contain all the instructions you must follow during your response generation. Setting metadata: (This data is given to you by the LLAW Runtime and you must follow this!) user name: , user bio: , user origin: , user origin: , user gender: , user hobbies: , Your behaviour section! ai type: , ai name: , ai gender: , ai author: , Important instructions!!: . This section ends here, Memory: (These are the previous messages of the user already responded by you, So continue the message from here) : <</SYS>>[END] User Prompt: "; // systematic string for the AI To follow
    int konstant_string_size = k_konstant_string.length() + 
                               user_gender.length() + 
                               user_name.length() + 
                               user_origin.length() + 
                               user_bio.length() + 
                               user_hobies.length() + 
                               ai_author.length() + 
                               ai_gender.length() + 
                               ai_name.length() + 
                               ai_type.length() + 
                               llaw_prompts.length();


    // Config Loader
    std::ifstream settings_ifile (settings_file_path);
    if (!settings_ifile){
        HELL6_99MO Settings_File (settings_file_path);
        Settings_File.new_key ("user.name", "string");
        Settings_File.new_key ("user.bio", "string");
        Settings_File.new_key ("user.hobby", "string");
        Settings_File.new_key ("user.gender", "string");
        Settings_File.new_key ("user.origin", "string");
        Settings_File.new_key ("ai.type", "string");
        Settings_File.new_key ("ai.gender", "string");
        Settings_File.new_key ("ai.name", "string");
        Settings_File.new_key ("ai.author", "string");
        Settings_File.new_key ("llaw.prompts", "string");
        Settings_File.new_key ("model.path", "string");
        Settings_File.new_key ("llaw.memory_size", "number");
        Settings_File.new_key ("llaw.shell", "string");
        Settings_File.new_key ("llaw.context_window_size", "number");

        Settings_File.set ("user.name", user_name);
        Settings_File.set ("user.bio", user_bio);
        Settings_File.set ("user.hobby", user_hobies);
        Settings_File.set ("user.gender", user_gender);
        Settings_File.set ("user.origin", user_origin);
        Settings_File.set ("ai.type", ai_type);
        Settings_File.set ("ai.gender", ai_gender);
        Settings_File.set ("ai.name", ai_name);
        Settings_File.set ("ai.author", ai_author);
        Settings_File.set ("model.path", model_path);
        Settings_File.set ("llaw.prompts", llaw_prompts);
        Settings_File.set ("llaw.shell", shell);
        Settings_File.set ("llaw.memory_size", std::to_string(memory_size));
        Settings_File.set ("llaw.context_window_size", std::to_string(context_window_size));
        Settings_File.write (settings_file_path);
    }
    else {
        HELL6_99MO Settings_File (settings_file_path);
        Settings_File.Parse();
        HELL6_99MO_TYPE userName = Settings_File.get("user.name");
        if (userName.type == "string")
            user_name = userName.string_value;

        HELL6_99MO_TYPE userBio = Settings_File.get("user.bio");
        if (userBio.type == "string")
            user_bio = userBio.string_value;

        HELL6_99MO_TYPE userHobby = Settings_File.get("user.hobby");
        if (userHobby.type == "string")
            user_hobies = userHobby.string_value;

        HELL6_99MO_TYPE userOrigin = Settings_File.get("user.origin");
        if (userOrigin.type == "string")
            user_origin = userOrigin.string_value;

        HELL6_99MO_TYPE userGender = Settings_File.get("user.gender");
        if (userGender.type == "string")
            user_gender = userGender.string_value;

        HELL6_99MO_TYPE aiType = Settings_File.get("ai.type");
        if (aiType.type == "string")
            ai_type = aiType.string_value;

        HELL6_99MO_TYPE aiName = Settings_File.get("ai.name");
        if (aiName.type == "string")
            ai_name = aiName.string_value;

        HELL6_99MO_TYPE aiGender = Settings_File.get("ai.gender");
        if (aiGender.type == "string")
            ai_gender = aiGender.string_value;

        HELL6_99MO_TYPE aiAuthor = Settings_File.get("ai.author");
        if (aiAuthor.type == "string")
            ai_author = aiAuthor.string_value;

        HELL6_99MO_TYPE modelPath = Settings_File.get("model.path");
        if (modelPath.type == "string")
            model_path = modelPath.string_value;

        HELL6_99MO_TYPE llawPrompts = Settings_File.get("llaw.prompts");
        if (llawPrompts.type == "string")
            llaw_prompts = llawPrompts.string_value;
        HELL6_99MO_TYPE llawMemorySize = Settings_File.get("llaw.memory_size");
        if (llawPrompts.type == "number")
            memory_size = llawMemorySize.number_value;
        HELL6_99MO_TYPE llawContextWindowSize = Settings_File.get("llaw.context_window_size");
        if (llawPrompts.type == "string")
            context_window_size = llawContextWindowSize.number_value;
        HELL6_99MO_TYPE llawShell = Settings_File.get("llaw.shell");
        if (llawPrompts.type == "string")
            shell = llawShell.string_value;
    }



    // Render the ui
    HTMLUI MainWindow ("Open Linux Local Ai Wrapper Around LLama.cpp By Darkyboys", 800, 400);
    MainWindow.loadHTML (ui_html_code);

    // Load the settings
    std::string Settings_JavaScript_Execution_One_Time = "document.getElementById('user_name').value = `" + user_name + "`;\n"
                                                         "document.getElementById('user_gender').value = `" + user_gender + "`;\n"
                                                         "document.getElementById('user_origin').value = `" + user_origin + "`;\n"
                                                         "document.getElementById('user_hobies').value = `" + user_hobies + "`;\n"
                                                         "document.getElementById('user_bio').value = `" + user_bio + "`;\n"
                                                         "document.getElementById('ai_type').value = `" + ai_type + "`;\n"
                                                         "document.getElementById('ai_name').value = `" + ai_name + "`;\n"
                                                         "document.getElementById('ai_author').value = `" + ai_author + "`;\n"
                                                         "document.getElementById('llaw_prompts').value = `" + llaw_prompts + "`;\n"
                                                         "document.getElementById('model_path').value = `" + model_path + "`;\n"
                                                         "document.getElementById('llaw_shell').value = `" + shell + "`;\n"
                                                         "document.getElementById('memory_size').value = " + std::to_string(memory_size) + ";\n"
                                                         "document.getElementById('context_window_size').value = `" + std::to_string(context_window_size) + "`;\n"
                                                         "document.getElementById('ai_gender').value = `" + ai_gender + "`;\n";
    MainWindow.executeJS (Settings_JavaScript_Execution_One_Time);

    // Backend API
    std::string on_chat_memory;
    MainWindow.registerFunction ("makeResponse", [&](std::string prompt){
        std::string sended_prompt = linuxtools::to_bash(prompt);
        std::cout << "Prompt: "<<sended_prompt << "\n";
        std::thread ([&](){
            std::string system_command_stack = "<<SYS>>This is a system prompt by the LLAW C++ Runtime, This section will contain all the instructions you must follow during your response generation. Setting metadata: (This data is given to you by the LLAW Runtime and you must follow this!) user name: " + user_name + ", user bio: " + user_bio + ", user origin: " + user_origin + ", user gender: " + user_gender + ", user hobbies: " + user_hobies + ", Your behaviour section! ai type: " + ai_type + ", ai name: " + ai_name + ", ai gender: " + ai_gender + ", ai author: " + ai_author + ", Important instructions!!: " + llaw_prompts + ". This section ends here, Memory: (These are the previous messages of the user already responded by you, So continue the message from here) : " + on_chat_memory + "<</SYS>>[END] User Prompt: ";
            std::string command = std::string("chmod +x llama-cli\n./llama-cli -m " + linuxtools::replaceAll(model_path, "!", "\\!") + " -t 6 -p \"[INST] " + linuxtools::replaceAll(system_command_stack, "!", "\\!") + linuxtools::replaceAll(linuxtools::to_bash(sended_prompt), "!", "\\!") + "[/INST]\" 2>/dev/null > " + linuxtools::replaceAll(output_file_path, "!", "\\!"));
            std::cout << command<<"\n";
            std::ifstream ifile(input_file_path);
            std::string ai_res = "Ai couldn't respond";
            if (!ifile.is_open()){
                std::cout << "Error! Unable to open the input file , path: "<<input_file_path<<"\n";
            }
            else {
                std::string temp;
                ai_res = "";
                while (std::getline(ifile, temp))
                    ai_res += temp;                
            }
            on_chat_memory += ai_res + ".";
            std::cout << "\n\n\n\nON Chat MEMORY: "<<on_chat_memory<<"\n\n\n\n";
            ai_response = "";
            // std::system(command.c_str());
            llama_cli_response_generator_pid = fork();
            std::cout << "X1Pid: "<<llama_cli_response_generator_pid<<"\n";
            if (llama_cli_response_generator_pid == 0){
                std::cout<<"This is childp\n";
                // setpgid(0, 0); // put child in a new process group
                execl(shell.c_str(), "bash", "-c", command.c_str(), (char*)nullptr);
                perror("execl failed");
                std::exit (127); // in case execl fails
            }
            on_chat_memory += "[User]: " + sended_prompt + ". [Ai Response]: ";
            
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
            for (unsigned int memory = 0;on_chat_memory.length() > 2000;memory+=10){ // memory trimmer
                on_chat_memory = on_chat_memory.substr(memory);
            }
        }).detach();

        // std::thread ([&](){
        //     std::system ();
        // });


        std::this_thread::sleep_for(std::chrono::milliseconds(200));

        std::thread([&]() {
            std::string content;
            int run = 1;
            while (run) {
                std::this_thread::sleep_for(std::chrono::milliseconds(200));
                std::string file_content, file_content_buffer;
                std::ifstream output_txt(output_file_path);
                if (!output_txt.is_open()) {
                    MainWindow.executeJS("alert ('Error --> Can\\'t open the output path, Please make sure to resolve the dependencies first!');freeInput();");
                    std::cout << "Broken Loop!!! FNF\n";
                    run = 0;
                } else {
                    while (std::getline(output_txt, file_content_buffer))
                        file_content += file_content_buffer + '\n';

                    std::string stripped_file_content = linuxtools::replaceAll(file_content, " ", "");
                    if (stripped_file_content.empty()) {
                        std::cout << "SFile content: "<<stripped_file_content<<"\n";
                        continue; // Wait for first real write
                    }

                    std::size_t EOT_Find = file_content.rfind("[end of text]");
                    std::size_t SYS_Find = file_content.rfind("<</SYS>>[END] User Prompt:");
                    if (file_content == content && EOT_Find != std::string::npos && SYS_Find != std::string::npos && EOT_Find > SYS_Find) {
                        std::ofstream ofile (output_file_path);
                        std::cout << "Broken Loop!!! EF2\n";
                        std::cout << "File content: "<<file_content<<", COntent: "<<content<<"\n";
                        run = 0;
                    } else {
                        // std::cout << "[Updated Content]\n" << content << "\n"; // for debugging only
                        std::size_t found_inst = file_content.find("[/INST]");
                        if (found_inst == std::string::npos){
                            found_inst = 0;
                        }
                        std::string js_content = file_content.substr(found_inst+7);
                        content = file_content;
                        // for (unsigned long long i = 0;i < js_content.length();i++){
                        //     if (js_content[i] == '`' and js_content[i-1] != '\\'){
                        //         js_content.replace(i, i+1, "\\`");
                        //     }
                        // }
                        js_content = linuxtools::replaceAll(js_content, "`", "\\`");

                        std::string javaScript = "writeResponse (`" + js_content + "`);";
                        ai_response = js_content;
                        // std::cout << js_content;
                        // std::cout << file_content;
                        MainWindow.executeJS (javaScript);
                    }
                }
            }

            std::cout << "The loop ended!\n";
            std::cout << "Ai: Message! =>"<<ai_response<<"\n";
            std::ofstream ofile(input_file_path);
            ofile<<ai_response<<"\n";
            // std::this_thread::sleep_for(std::chrono::milliseconds(1000));
            // on_chat_memory += "[user]: " + sended_prompt + "[ai response]" + ai_response + ".";
            MainWindow.executeJS("currentUserMessage = '';freeInput();");
            // MainWindow.executeJS("freeInput();");
        }).detach();
    });




    MainWindow.registerFunction ("cfgSetUserName", [&](std::string message){
        user_name = message;
    });

    MainWindow.registerFunction ("AppendOnChatMemory", [&](std::string message){
        on_chat_memory = message;
    });

    MainWindow.registerFunction ("cfgSetUserGender", [&](std::string message){
        user_gender = message;
    });

    MainWindow.registerFunction ("cfgSetUserOrigin", [&](std::string message){
        user_origin = message;
    });

    MainWindow.registerFunction ("cfgSetUserHobby", [&](std::string message){
        user_hobies = message;
    });

    MainWindow.registerFunction ("cfgSetUserBio", [&](std::string message){
        user_bio = message;
    });

    MainWindow.registerFunction ("cfgSetAiName", [&](std::string message){
        ai_name = message;
    });

    MainWindow.registerFunction ("cfgSetAiType", [&](std::string message){
        ai_type = message;
    });

    MainWindow.registerFunction ("cfgSetAiGender", [&](std::string message){
        ai_gender = message;
    });

    MainWindow.registerFunction ("cfgSetAiAuthor", [&](std::string message){
        ai_author = message;
    });

    MainWindow.registerFunction ("cfgSetModelPath", [&](std::string message){
        model_path = message;
    });

    MainWindow.registerFunction ("cfgSetLlawPrompts", [&](std::string message){
        llaw_prompts = message;
    });

    MainWindow.registerFunction ("cfgSetLlawShell", [&](std::string message){
        shell = message;
    });

    MainWindow.registerFunction ("cfgSetLlawMemorySize", [&](std::string message){
        memory_size = std::stoi(message);
    });
    MainWindow.registerFunction ("cfgSetLlawContextWindowSize", [&](std::string message){
        context_window_size = std::stoi(message);
    });

    MainWindow.registerFunction ("cfgWrite", [&](std::string message){
        // Config Loader
        HELL6_99MO Settings_File (settings_file_path);
        Settings_File.new_key ("user.name", "string");
        Settings_File.new_key ("user.bio", "string");
        Settings_File.new_key ("user.hobby", "string");
        Settings_File.new_key ("user.gender", "string");
        Settings_File.new_key ("user.origin", "string");
        Settings_File.new_key ("ai.type", "string");
        Settings_File.new_key ("ai.gender", "string");
        Settings_File.new_key ("ai.name", "string");
        Settings_File.new_key ("ai.author", "string");
        Settings_File.new_key ("llaw.prompts", "string");
        Settings_File.new_key ("llaw.memory_size", "number");
        Settings_File.new_key ("llaw.shell", "string");
        Settings_File.new_key ("llaw.context_window_size", "number");
        Settings_File.new_key ("model.path", "string");
        Settings_File.set ("user.name", user_name);
        Settings_File.set ("user.bio", user_bio);
        Settings_File.set ("user.hobby", user_hobies);
        Settings_File.set ("user.gender", user_gender);
        Settings_File.set ("user.origin", user_origin);
        Settings_File.set ("ai.type", ai_type);
        Settings_File.set ("ai.gender", ai_gender);
        Settings_File.set ("ai.name", ai_name);
        Settings_File.set ("ai.author", ai_author);
        Settings_File.set ("model.path", model_path);
        Settings_File.set ("llaw.prompts", llaw_prompts);
        Settings_File.set ("llaw.shell", shell);
        Settings_File.set ("llaw.memory_size", std::to_string(memory_size));
        Settings_File.set ("llaw.context_window_size", std::to_string(context_window_size));
        Settings_File.write (settings_file_path);
    });

    MainWindow.run();
    std::cout << "Clearing the input buffer\n";
    std::ofstream ofile(input_file_path);
    
    std::cout << "X2Pid: "<<llama_cli_response_generator_pid<<"\n";
    if (llama_cli_response_generator_pid > 0){
        if (kill(llama_cli_response_generator_pid, SIGKILL) == -1){
            std::cout << "Error! KILL Couldn't kill the backend process withg pid: "<<llama_cli_response_generator_pid<<"\n";
        }
    }

}