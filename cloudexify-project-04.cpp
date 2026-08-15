#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include<iomanip>
#include<ctime>
#include<sstream>
#include<limits>
using namespace std;

struct Book{
int id;
string title;
string author;
string isbn;
int total;
int avail;
double price;
};

struct Member{
int id;
string name;
string email;
string joined;
int booksout;
};

struct Issue{
int bookid;
int memid;
string idate;
string ddate;
double fine;
bool ret;
};

vector<Book> books;
vector<Member> mems;
vector<Issue> issues;

int nextbid=1;
int nextmid=1;
double finerate=5.0;
int loandays=14;

int getint(string msg){
int v;
cout<<msg;
cin>>v;
while(cin.fail()){
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(),'\n');
cout<<"Invalid! Enter a number: ";
cin>>v;
}
return v;
}

double getpos(string msg){
double v;
cout<<msg;
cin>>v;
while(cin.fail()||v<0){
if(cin.fail()){
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(),'\n');
}
cout<<"Invalid! Enter a positive number: ";
cin>>v;
}
return v;
}

bool validEmail(string e){
int at=e.find('@');
if(at==string::npos || at==0) return false;
int dot=e.find('.',at);
if(dot==string::npos || dot==(int)e.length()-1) return false;
return true;
}

string getEmail(){
string e;
cout<<"Email: ";
getline(cin,e);
while(!validEmail(e)){
cout<<"Invalid email format! Try again (e.g. name@example.com): ";
getline(cin,e);
}
return e;
}

string today(){
time_t now=time(0);
tm* t=localtime(&now);
char buf[20];
sprintf(buf,"%04d-%02d-%02d",1900+t->tm_year,1+t->tm_mon,t->tm_mday);
return string(buf);
}

int daysgap(string d1,string d2){
tm t1={},t2={};
sscanf(d1.c_str(),"%d-%d-%d",&t1.tm_year,&t1.tm_mon,&t1.tm_mday);
sscanf(d2.c_str(),"%d-%d-%d",&t2.tm_year,&t2.tm_mon,&t2.tm_mday);
t1.tm_year-=1900; t1.tm_mon-=1;
t2.tm_year-=1900; t2.tm_mon-=1;
time_t tm1=mktime(&t1);
time_t tm2=mktime(&t2);
double diff=difftime(tm2,tm1)/(60*60*24);
return (int)diff;
}

string adddays(string d,int n){
tm t={};
sscanf(d.c_str(),"%d-%d-%d",&t.tm_year,&t.tm_mon,&t.tm_mday);
t.tm_year-=1900; t.tm_mon-=1;
time_t tt=mktime(&t);
tt+=n*24*60*60;
tm* nt=localtime(&tt);
char buf[20];
sprintf(buf,"%04d-%02d-%02d",1900+nt->tm_year,1+nt->tm_mon,nt->tm_mday);
return string(buf);
}

Book* findbook(int id){
for(int i=0;i<books.size();i++){
if(books[i].id==id) return &books[i];
}
return nullptr;
}

Member* findmem(int id){
for(int i=0;i<mems.size();i++){
if(mems[i].id==id) return &mems[i];
}
return nullptr;
}

void addBook(){
Book b;
b.id=nextbid;
cout<<"\n--- ADD BOOK ---"<<endl;
cout<<"Title: ";
cin.ignore();
getline(cin,b.title);
cout<<"Author: ";
getline(cin,b.author);
cout<<"ISBN: ";
getline(cin,b.isbn);

for(int i=0;i<books.size();i++){
if(books[i].isbn==b.isbn){
cout<<"A book with this ISBN already exists! Book not added."<<endl;
return;
}
}

b.total=getint("Total Copies: ");
b.avail=b.total;
b.price=getpos("Price (Rs): ");
books.push_back(b);
nextbid++;
cout<<"Book added! ID: "<<b.id<<endl;
}

void addMember(){
Member m;
m.id=nextmid;
cout<<"\n--- ADD MEMBER ---"<<endl;
cout<<"Name: ";
cin.ignore();
getline(cin,m.name);

m.email=getEmail();
bool dup=false;
for(int i=0;i<mems.size();i++){
if(mems[i].email==m.email){
dup=true;
break;
}
}
if(dup){
cout<<"A member with this email already exists! Member not added."<<endl;
return;
}

m.joined=today();
m.booksout=0;
mems.push_back(m);
nextmid++;
cout<<"Member added! ID: "<<m.id<<endl;
}

void issueBook(){
if(books.empty()||mems.empty()){
cout<<"Add books and members first!"<<endl;
return;
}
int bid=getint("Book ID: ");
int mid=getint("Member ID: ");
Book* b=findbook(bid);
Member* m=findmem(mid);
if(b==nullptr||m==nullptr){
cout<<"Book or Member not found!"<<endl;
return;
}
if(b->avail<=0){
cout<<"No copies available!"<<endl;
return;
}
if(m->booksout>=3){
cout<<"This member already has 3 books issued! Return one before issuing another."<<endl;
return;
}
for(int i=0;i<issues.size();i++){
if(issues[i].bookid==bid && issues[i].memid==mid && !issues[i].ret){
cout<<"This member already has this exact book issued and not returned!"<<endl;
return;
}
}

Issue is;
is.bookid=bid;
is.memid=mid;
is.idate=today();
is.ddate=adddays(is.idate,loandays);
is.fine=0;
is.ret=false;
issues.push_back(is);
b->avail--;
m->booksout++;
cout<<"Book issued! Due date: "<<is.ddate<<endl;
}

void returnBook(){
if(issues.empty()){
cout<<"No issued books!"<<endl;
return;
}
int bid=getint("Book ID: ");
int mid=getint("Member ID: ");
for(int i=0;i<issues.size();i++){
if(issues[i].bookid==bid && issues[i].memid==mid && !issues[i].ret){
string t=today();
int over=daysgap(issues[i].ddate,t);
if(over>0){
issues[i].fine=over*finerate;
cout<<"Overdue by "<<over<<" days. Fine: Rs "<<fixed<<setprecision(2)<<issues[i].fine<<endl;
}else{
issues[i].fine=0;
cout<<"Returned on time. No fine."<<endl;
}
issues[i].ret=true;
Book* b=findbook(bid);
Member* m=findmem(mid);
if(b!=nullptr) b->avail++;
if(m!=nullptr && m->booksout>0) m->booksout--;
cout<<"Book returned!"<<endl;
return;
}
}
cout<<"No matching active issue found!"<<endl;
}

void searchBook(){
if(books.empty()){
cout<<"No books yet!"<<endl;
return;
}
string s;
cout<<"Enter title or ISBN: ";
cin.ignore();
getline(cin,s);
bool found=false;
for(int i=0;i<books.size();i++){
if(books[i].title.find(s)!=string::npos || books[i].isbn.find(s)!=string::npos){
cout<<"ID: "<<books[i].id<<" | Title: "<<books[i].title<<" | Author: "<<books[i].author
<<" | Available: "<<books[i].avail<<"/"<<books[i].total<<endl;
found=true;
}
}
if(!found) cout<<"No matching book found."<<endl;
}

void viewBooks(){
if(books.empty()){
cout<<"No books yet!"<<endl;
return;
}
cout<<"\n--- ALL BOOKS ---"<<endl;
cout<<left<<setw(5)<<"ID"<<setw(25)<<"Title"<<setw(18)<<"Author"<<setw(10)<<"Avail"<<setw(10)<<"Total"<<endl;
cout<<string(68,'-')<<endl;
for(int i=0;i<books.size();i++){
cout<<left<<setw(5)<<books[i].id<<setw(25)<<books[i].title<<setw(18)<<books[i].author
<<setw(10)<<books[i].avail<<setw(10)<<books[i].total<<endl;
}
}

void viewMembers(){
if(mems.empty()){
cout<<"No members yet!"<<endl;
return;
}
cout<<"\n--- ALL MEMBERS ---"<<endl;
cout<<left<<setw(5)<<"ID"<<setw(20)<<"Name"<<setw(25)<<"Email"<<setw(12)<<"Books Out"<<endl;
cout<<string(62,'-')<<endl;
for(int i=0;i<mems.size();i++){
cout<<left<<setw(5)<<mems[i].id<<setw(20)<<mems[i].name<<setw(25)<<mems[i].email
<<setw(12)<<mems[i].booksout<<endl;
}
}

void memHistory(){
int mid=getint("Member ID: ");
Member* m=findmem(mid);
if(m==nullptr){
cout<<"Member not found!"<<endl;
return;
}
cout<<"\n--- HISTORY FOR "<<m->name<<" ---"<<endl;
bool found=false;
for(int i=0;i<issues.size();i++){
if(issues[i].memid==mid){
Book* b=findbook(issues[i].bookid);
string t=(b!=nullptr)?b->title:"Unknown";
cout<<"Book: "<<t<<" | Issued: "<<issues[i].idate<<" | Due: "<<issues[i].ddate
<<" | Returned: "<<(issues[i].ret?"Yes":"No")<<" | Fine: Rs "<<fixed<<setprecision(2)<<issues[i].fine<<endl;
found=true;
}
}
if(!found) cout<<"No history found for this member."<<endl;
}

void financeReport(){
double totalfine=0;
int totalissued=issues.size();
int totalret=0;
double bookval=0;
for(int i=0;i<issues.size();i++){
totalfine+=issues[i].fine;
if(issues[i].ret) totalret++;
}
for(int i=0;i<books.size();i++){
bookval+=books[i].price*books[i].total;
}
cout<<"\n--- FINANCE REPORT ---"<<endl;
cout<<"Total Books in Library : "<<books.size()<<endl;
cout<<"Total Members          : "<<mems.size()<<endl;
cout<<"Total Books Issued Ever: "<<totalissued<<endl;
cout<<"Currently Returned     : "<<totalret<<endl;
cout<<"Currently Out          : "<<totalissued-totalret<<endl;
cout<<"Total Fines Collected  : Rs "<<fixed<<setprecision(2)<<totalfine<<endl;
cout<<"Total Library Value    : Rs "<<fixed<<setprecision(2)<<bookval<<endl;
}

void saveLib(){
ofstream bf("books.dat");
if(bf){
bf<<books.size()<<"\n"<<nextbid<<"\n";
for(int i=0;i<books.size();i++){
bf<<books[i].id<<"|"<<books[i].title<<"|"<<books[i].author<<"|"<<books[i].isbn<<"|"
<<books[i].total<<"|"<<books[i].avail<<"|"<<books[i].price<<"\n";
}
bf.close();
}
ofstream mf("members.dat");
if(mf){
mf<<mems.size()<<"\n"<<nextmid<<"\n";
for(int i=0;i<mems.size();i++){
mf<<mems[i].id<<"|"<<mems[i].name<<"|"<<mems[i].email<<"|"
<<mems[i].joined<<"|"<<mems[i].booksout<<"\n";
}
mf.close();
}
ofstream isf("issues.dat");
if(isf){
isf<<issues.size()<<"\n";
for(int i=0;i<issues.size();i++){
isf<<issues[i].bookid<<"|"<<issues[i].memid<<"|"<<issues[i].idate<<"|"
<<issues[i].ddate<<"|"<<issues[i].fine<<"|"<<issues[i].ret<<"\n";
}
isf.close();
}
cout<<"Library data saved!"<<endl;
}

void loadLib(){
ifstream bf("books.dat");
if(bf){
int cnt;
bf>>cnt;
bf>>nextbid;
bf.ignore();
books.clear();
for(int i=0;i<cnt;i++){
string line;
getline(bf,line);
stringstream ss(line);
string f;
Book b;
getline(ss,f,'|'); b.id=stoi(f);
getline(ss,b.title,'|');
getline(ss,b.author,'|');
getline(ss,b.isbn,'|');
getline(ss,f,'|'); b.total=stoi(f);
getline(ss,f,'|'); b.avail=stoi(f);
getline(ss,f,'|'); b.price=stod(f);
books.push_back(b);
}
bf.close();
}
ifstream mf("members.dat");
if(mf){
int cnt;
mf>>cnt;
mf>>nextmid;
mf.ignore();
mems.clear();
for(int i=0;i<cnt;i++){
string line;
getline(mf,line);
stringstream ss(line);
string f;
Member m;
getline(ss,f,'|'); m.id=stoi(f);
getline(ss,m.name,'|');
getline(ss,m.email,'|');
getline(ss,m.joined,'|');
getline(ss,f,'|'); m.booksout=stoi(f);
mems.push_back(m);
}
mf.close();
}
ifstream isf("issues.dat");
if(isf){
int cnt;
isf>>cnt;
isf.ignore();
issues.clear();
for(int i=0;i<cnt;i++){
string line;
getline(isf,line);
stringstream ss(line);
string f;
Issue is;
getline(ss,f,'|'); is.bookid=stoi(f);
getline(ss,f,'|'); is.memid=stoi(f);
getline(ss,is.idate,'|');
getline(ss,is.ddate,'|');
getline(ss,f,'|'); is.fine=stod(f);
getline(ss,f,'|'); is.ret=(f=="1");
issues.push_back(is);
}
isf.close();
}
cout<<"Library data loaded!"<<endl;
}

void menu(){
cout<<"\n===== LIBRARY MANAGEMENT SYSTEM ====="<<endl;
cout<<"1. Add Book"<<endl;
cout<<"2. Add Member"<<endl;
cout<<"3. Issue Book"<<endl;
cout<<"4. Return Book"<<endl;
cout<<"5. Search Book"<<endl;
cout<<"6. View All Books"<<endl;
cout<<"7. View Members"<<endl;
cout<<"8. Member History"<<endl;
cout<<"9. Finance Report"<<endl;
cout<<"10. Save Data"<<endl;
cout<<"11. Load Data"<<endl;
cout<<"12. Exit"<<endl;
cout<<"Enter choice: ";
}

int main(){
int ch;
cout<<"Loading library data (if any)..."<<endl;
loadLib();
do{
menu();
cin>>ch;
if(cin.fail()){
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(),'\n');
cout<<"Invalid input! Please enter a number."<<endl;
continue;
}
switch(ch){
case 1: addBook(); break;
case 2: addMember(); break;
case 3: issueBook(); break;
case 4: returnBook(); break;
case 5: searchBook(); break;
case 6: viewBooks(); break;
case 7: viewMembers(); break;
case 8: memHistory(); break;
case 9: financeReport(); break;
case 10: saveLib(); break;
case 11: loadLib(); break;
case 12: cout<<"Goodbye!"<<endl; break;
default: cout<<"Invalid choice! Try again."<<endl;
}
}while(ch!=12);
return 0;
}
