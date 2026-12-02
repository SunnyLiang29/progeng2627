#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

std::vector<std::string> read_file(std::string filename){
    std::vector<std::string> out;
    std::ifstream infile;
    infile.open(filename);
    std::string tmp;
    while(std::getline(infile,tmp)){
        out.push_back(tmp);
    }
    return out;
}

std::vector<int> same_char(std::string text, char word){
    std::vector<int> position;
    for(int i=0 ; i< text.size();i++){
        if(word==text[i]){
            position.push_back(i);
        }
    }
    return position;
}// find whether or not the char are same(first word)

int same_word(std::string text, std::string word){ // word are same or not 
    std::vector<int> fword =same_char(text,word[0]); 
    int n=0;
    if(fword.size()!=0){
        for(int i=0;i<fword.size();i++){
            if(fword[i]>text.size()-word.size()){
                    n=-1;
            }
            else{
                for(int j=0;j<word.size();j++){
                    if(text[fword[i]+j]!=word[j]){
                        n=-1;
                        }
                    }
                if(n==-1){
                    n=-1;
                    }
                else(n=i);
            }
        }
    }
    else{ n =-1;}
    return n;

}// i -- same; -1 -- not same

std::string col(const std::vector<std::string>&text,int c){
    std::string out;
        for(int i=0; i< text.size(); i++){
            out.push_back(text[i][c]);
        }
    return out;
}// col-- string


void find_solution(const std::vector<std::string> & text,
            const std::vector<std::string>&wordlist,
            std::vector<int>& indicator1,
            std::vector<int>& wordnumber1,
            std::vector<int>& linenumber,
            std::vector<int>& indicator2,
            std::vector<int>& wordnumber2,
            std::vector<int>& colnumber)
{
    for(int i=0; i<wordlist.size();i++){
        for(int j=0; j<text.size();j++){
            if(same_word(text[j],wordlist[i])!=-1){
                indicator1.push_back(same_word(text[j],wordlist[i]));
                wordnumber1.push_back(i);
                linenumber.push_back(j);
            }

        }

    }


    std::vector<std::string> col1;
    for(int i=0; i<text[0].size();i++){
         col1.push_back(col(text,i));}


    for(int i=0; i<wordlist.size();i++){
        for(int j=0; j<col1.size();j++){
            if(same_word(col1[j],wordlist[i])!=-1){
                indicator2.push_back(same_word(col1[j],wordlist[i]));
                wordnumber2.push_back(i);
                colnumber.push_back(j);
            }

        }

    }


    
}

int search_vector(std::string s, const std::vector<std::string>& vin){
    for(int i=0; i<vin.size(); i++){
        if(s==vin[i]){
            return i;
        }
    }
    return -1;
} 


std::vector<std::string> no_find(const std::vector<std::string>&wordlist,
                                        const std::vector<int>& wordnumber1,
                                        const std::vector<int>& wordnumber2,
                                        std::vector<std::string>& word){
        std::vector<std::string> out;
        for(int i=0; i< wordnumber1.size();i++){
            word.push_back(wordlist[wordnumber1[i]]);
        }
        for(int i=0; i< wordnumber2.size();i++){
            word.push_back(wordlist[wordnumber2[i]]);
        }

        for(int i=0; i<wordlist.size();i++){
                if(search_vector(wordlist[i],word)==-1){
                    out.push_back(wordlist[i]);
                }
            }
        return out ;
        }

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    std::vector<int> indicator1;
    std::vector<int> wordnumber1;
    std::vector<int> linenumber;
    std::vector<int> indicator2;
    std::vector<int> wordnumber2;
    std::vector<int> colnumber;
    
    find_solution(grid,words,indicator1, wordnumber1, linenumber, indicator2, wordnumber2, colnumber);
    not_found = no_find(words,wordnumber1,wordnumber2,solution);
    
}
        /*for(int i=0; i<word.size();i++){
             bool find = false;
            for(int j=o; j<wordlist.size()&& find== false;j++){
                if(wordlist[j]==word[i]){
                    find= true;
                }
            }
            if(find == false){
                out.pushback(word[i]);
            }
        }*/

std::string print_out( const std::vector<std::string>& grid, const std::vector<std::string>& words){
    std::vector<int> indicator1;
    std::vector<int> wordnumber1;
    std::vector<int> linenumber;
    std::vector<int> indicator2;
    std::vector<int> wordnumber2;
    std::vector<int> colnumber; 
    std::stringstream out;
    std::vector<std::string> tmp;
    std::stringstream row;
    find_solution(grid,words,indicator1, wordnumber1, linenumber, indicator2, wordnumber2, colnumber);
    for(int i=0; i<grid.size();i++){
        row.clear();
        for(int j=0; j<grid[0].size();j++){
            row << '#';
        }
        tmp.push_back(row.str());
    }
    for(int i=0; i< linenumber.size();i++){
        for(int j=0; j< words[wordnumber1[i]].size();j++){
        tmp[linenumber[i]][indicator1[i]+j]=words[wordnumber1[i]][j];}
    }
    for(int i=0; i< colnumber.size();i++){
        for(int j=0; j< words[wordnumber2[i]].size();j++){ 
            tmp[indicator2[i]+j][colnumber[i]]=words[wordnumber2[i]][j];}
    }
    for(int i=0; i< tmp.size(); i++){
        for(int j=0; j<tmp[0].size();j++){
        out<< tmp[i][j] << '\t';
        }
        out<< '\n';
    }
    return out.str();
}
    int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid,words,solution,not_found);

    for(int i=0;i<solution.size();i++){
    std::cout<< solution[i]<< " ";}
    std::cout << std::endl;
    for(int i=0;i<not_found.size();i++){
    std::cout<< not_found[i]<< " ";}

    std::cout << std::endl;

    std::cout << print_out(grid,words);

}
