#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

std::vector<std::string> read_file(std::string filename,std::vector<std::string>&out){
    std::ifstream infile;
    std::vector<std::string> out;
    infile.open(filename);
    std::string tmp;
    while(std::getline(infile,tmp)){
        out.push_back(tmp);
    }
}

void same_char(std::string text, std::char word, std::vector<int> & indicator){
    std::vector<int> position;
    for(int i=0 ; i< text.size();i++){
        if(word==text[i]){
            position.push_back(i);
        }
    }
    
}

void same_word(std::string text, std::string word, int n){ // with position of first word
    std::vector<int> fword;
    int n=0;
    same_char(text,word[0],fword);
    if(fword.size()!=0){
        for(int i=0;i<fword.size();i++){
            for(int j= fword[i];j<fword[i]+word.size()-1;j++){
                if(text[j]!=word[j]){
                    int n=-1;
                }
            }
            int n=i;
        }
    }
    else{ int n =-1;}

}

std::vector<char> col(std::vector<std::string>text,int c){
    std::vector<char> out;
        for(int i=c; i< text.size(); i+= text[0].size()){
            out.push_back(text[i][c]);
        }
}


sol_row(std::vector<std::string> text,std::vector<std::string> wordlist ){
    std::vector<std::string> indicator;
    int n=0;
    
    for(int i=0; i<wordlist.size();i++){
        for(int j=0; j<text.size;j++){
            if(same_word(text[j],wordlist[i])!=-1){
            indicator.push_back(same_word(text[j],wordlist[i]);)
            }

        }

    }


    
}