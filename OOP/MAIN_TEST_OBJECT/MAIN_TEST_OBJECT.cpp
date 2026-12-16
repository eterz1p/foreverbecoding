#include<iostream>
#include<string>
#include<vector>
#include"strUtils.h"
#include"LogBox.h"

void printBox(const LogBox& box) {
  
}


int main()
{

  LogBox box(64, 7, '#', " LOG BOX ");





  std::vector<std::string> logs;

  std::string str1{"Takie sobie fajny strindzek"};
  std::string str2{"Cos tam ktos tam moze zmiesci sie"};
  std::string str3{"Tutaj robie takie dzikie dziwne akcje"};
  std::string str4{"Ale ze co niby tak nie jest zle czy cjak?"};
  std::string str5{"No i wbijam tutaj sobie wow robie akcje ze asz szal"};

  logs.push_back(str1);
  logs.push_back(str2);
  logs.push_back(str3);
  logs.push_back(str4);
  logs.push_back(str5);




  return 0;
}

//std::cout
//  << "### LOG #######################################################\n"
//  << "#> message                                                    #\n"
//  << "#>                                                            #\n"
//  << "#>                                                            #\n"
//  << "#>                                                            #\n"
//  << "#>                                                            #\n"
//  << "###############################################################";