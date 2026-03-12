#include <iostream>//printing 
#include <fstream>//file reader
#include <sstream>
#include <vector>//we need the guy from Despicable Me
#include <string>//words

using namespace std;

struct Node {//structs are cool.
    string name;
    string fullPath;
    vector<Node*> children;
    Node(const string& n,const string& p):name(n), fullPath(p){}
};
Node* root = new Node("","");
Node* findChild(Node* parent, const string& name){//finding any descendents of what we're looking for
    for(Node* child : parent ->children){
        if(child->name == name){
            return child;
        }
    }
    return nullptr;
}
Node* addChild(Node* parent, const string& name){//add stuff to the tree
    Node* existing = findChild(parent,name);
    if(existing){//prevents duplicates
        return existing;
    }
    string path = parent->fullPath.empty() ? name : parent->fullPath + "/" + name;//the path into the tree
    Node* child = new Node(name,path);
    parent->children.push_back(child);
    return child;
}
Node* insertPath(const string& path){//insert stuff into the tree.
    stringstream ss(path);
    string token;
    Node* current = root;
    while(getline(ss,token, '/')){
        if(token.empty()){
            continue;
        }
        current = addChild(current, token);
    }
    return current;
}
void findBySuffix (Node* node, const string& suffix, vector<Node*>& results) {//find the thing. This is needed since we're not going by the very origin of it so we/re going by the suffix of it.
    if(node->fullPath.size()>=suffix.size()&&node->fullPath.compare(node->fullPath.size()-suffix.size(),suffix.size(),suffix)==0){
        results.push_back(node);
    }
    for(Node* child : node->children){
       findBySuffix(child,suffix,results);
    }
}
void printTree(Node* node, int depth){//method for printing
    for(Node* child : node->children){
        for(int i = 0; i < depth*5; i++){
            cout << " ";
        }
        cout << child->name << endl;
        printTree(child,depth+1);
    }
}
int main(int argc, char* argv[]){//main code
    if(argc != 2) {
        cerr << "Usage: find ./directory" <<endl;//proper usage
        return 1;
    }
    ifstream doc("LinuxDir.txt");//hardcoded
    if(!doc){
        cerr << "Error: LinuxDir.txt not found, what the actual heck caused this"; //shouldn't pop up but just in case.
        return 1;
    }
    string line;
    Node* currentDir = nullptr;
    while(getline(doc,line)){
        if (line.empty()){
            continue;
        }
        if(line.back() == ':'){
            line.pop_back();
            currentDir = insertPath(line);
        }
        else if(currentDir){
            addChild(currentDir, line);
        }
    }
    doc.close();
    if(argc == 1){
        printTree(root,0);
        return 0;
    }
    vector<Node*>matches;
    findBySuffix(root,argv[1],matches);
    if(matches.empty()){//in case the directory doesn't exist.
        cout<< "Directory not found: " << argv[1] << endl;
        return 0;
    }
    for(Node* dir : matches){//printing stuff.
        cout << dir->name << "/" << endl;
        for(int i=0; i<5;i++) cout << " ";
        cout << dir->name << endl;
        printTree(dir,2);
        cout << endl;
    }
    return 0;
}