#include<iostream>
#include<filesystem>
#include<string>
#include<boost/program_options.hpp>
#include<boost/program_options/parsers.hpp>
#include<boost/program_options/variables_map.hpp>


namespace po = boost::program_options;
namespace fs = std::filesystem;


int main(int argc,char** argv){
    po::options_description con("command line options");
    con.add_options()
        ("input,i", po::value<std::string>(),"input file");
    po::variables_map vm;
    fs::path path = "inlet.in";
    try{
    po::store(po::parse_command_line(argc,argv,con),vm);
    po::notify(vm);
    if(vm.count("input")){
        path = vm["input"].as<std::string>();
    }
    }
    catch(const po::error& e){
        std::cout<< "incorrect user input";
    }
    if(!fs::exists(path)){
        std::cout << "file not found";
    }

    
}