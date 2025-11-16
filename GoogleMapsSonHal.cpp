#include<bits/stdc++.h>
#include<fstream>
#include<string>
#include<iostream>

#include <windows.h>
#include <shellapi.h>

#define endl "\n"
#define pb push_back

using namespace std;

int mesafe[82][82];
int kontrol[82][82];
int bas,bit, kap;
map<int, string> sehirler;
void readFile()
{
    ifstream file;
    file.open ("ilmesafe.txt");
    if (!file.is_open()) return;
	int i=1,j=1;
    int word;
    while (file >> word)
    {
        mesafe[i][j] = word;
        if(j==81){
		j=1;
		i++;
		}
		else j++;


    }
}
void controlGraph()
{
	int kapasite;
	cout<<"Lutfen aracinizin sarj kapasitesini giriniz";
	cin>>kapasite;
	kap = kapasite;
	for(int i=1;i<82;i++)
		for(int j=1;j<82;j++)
		{
			if(mesafe[i][j]<=kapasite)
                kontrol[i][j]=1;
            else
                kontrol[i][j]=0;
		}
}

  int product[82][82];


int MatrisCarpimi(int A[82][82], int B[82][82])
{

   int A1[82][82], B1[82][82];


    for (int row = 1; row < 82; row++)
            for (int col = 1; col < 82; col++)
                   {
                     A1[row][col]=A[row][col];
                      B1[row][col]=B[row][col];
                   }

   for(int i=1;i<82;i++)
    {
       for (int row = 1; row < 82; row++)
            for (int col = 1; col < 82; col++)
                   {
                     product[row][col]=0;
                   }
int baslangic =0;
        for (int row = 1; row < 82; row++) {
            for (int col = 1; col < 82; col++) {
                for (int inner = 1; inner < 82; inner++) {
                    baslangic =  product[row][col];
                    product[row][col] += A1[row][inner] * B1[inner][col];
                   /* if(baslangic!=product[row][col] && row == 38 && col == 22)
                        cout<<inner<<"\n";*/
                   }
            }

        }

        if(product[bas][bit]>0)
            return i;
        else
        {
              for (int row = 1; row < 82; row++)
              for (int col = 1; col < 82; col++)
                    A1[row][col]=product[row][col];

        }

    }
}

int cand;
int us[82][82];
int MatrisCarpimi_SP(int k, int yol[82][82])
{
      vector<int> rota[82][82];
      int carpan[82][82];
      int yol1[82][82];

     for (int row = 1; row < 82; row++)
            for (int col = 1; col < 82; col++)
                   {
                     if (kontrol[row][col] ) carpan[row][col]=yol[row][col]; else carpan[row][col]=1000000;
                     if (kontrol[row][col] ) yol1[row][col]=yol[row][col]; else yol1[row][col]=1000000;

                   }

   for(int s=1;s<=k;s++)
   {

    int baslangic=0;
    for(int i=1;i<82;i++)
    {

    for(int j=1;j<82;j++)
      {
         us[i][j] = 1000000;
        cand = -1;

      for(int z=1;z<82;z++)
       {
         baslangic = us[i][j];
         us[i][j]= min(us[i][j],(yol1[i][z]+carpan[z][j]));
         if (baslangic>us[i][j])
             {
                  cand = z;
             }

       }
       rota[i][j].push_back(cand);

      }
    }

       for(int i=1;i<82;i++)
       for(int j=1;j<82;j++)
      {
          carpan[i][j]=us[i][j];

      }

   }


   int start=bas, start1 =bas;

   int finish=bit;

   int e =rota[start][finish].size();
   vector<int> final_rota;
   final_rota.push_back(bas);
   vector<int> rota_son;
   rota_son.push_back(bas);
   while (e>0)
   {

   final_rota.push_back(rota[start][finish][e-1]);
   start = rota[start][finish][e-1];
    e--;
   }
    final_rota.push_back(bit);
    bool bul=false;
   for(int i=1;i<k+1;i++)
    {
        if (!bul)

         if ((mesafe[final_rota[i-1]][final_rota[i]]+mesafe[final_rota[i]][final_rota[i+1]])<kap)
          bul=true;
         else
          rota_son.push_back(final_rota[i]);
        else
         rota_son.push_back(final_rota[i]);
    }
    rota_son.push_back(bit);


   TCHAR url[1000]= "https://www.google.com/maps/dir";
  for(int i=0;i<rota_son.size();i++)
    {
        if (i!=(rota_son.size()-1))
        {cout<<rota_son[i]<<"  "<<rota_son[i+1]<<"  "<<mesafe[rota_son[i]][rota_son[i+1]]<<"km \n";
        LPCSTR sehir=(sehirler.upper_bound(rota_son[i]-1)->second.c_str());
        lstrcat(url, (LPCSTR)"/");
        lstrcat(url, sehir);
        }
        else
        {
            cout<<rota_son[i]<<" \n";
            LPCSTR sehir=(sehirler.upper_bound(rota_son[i]-1)->second.c_str());
            lstrcat(url, (LPCSTR)"/");
            lstrcat(url, sehir);
        }
    }

    ShellExecute(0, 0,url, 0, 0 , SW_SHOW );
    cout<<"Toplam mesafe"<<us[bas][bit]<<"\n";
    cout<<"Orijinal mesafe"<<mesafe[bas][bit]<<"\n";


}



int main()
{

sehirler.insert(pair<int, string>(1,"Adana"));
sehirler.insert(pair<int, string>(2,"Adiyaman"));
sehirler.insert(pair<int, string>(3,"Afyon"));
sehirler.insert(pair<int, string>(4,"Agri"));
sehirler.insert(pair<int, string>(5,"Amasya"));
sehirler.insert(pair<int, string>(6,"Ankara"));
sehirler.insert(pair<int, string>(7,"Antalya"));
sehirler.insert(pair<int, string>(8,"Artvin"));
sehirler.insert(pair<int, string>(9,"Aydin"));
sehirler.insert(pair<int, string>(10,"Balikesir"));
sehirler.insert(pair<int, string>(11,"Bilecik"));
sehirler.insert(pair<int, string>(12,"Bingol"));
sehirler.insert(pair<int, string>(13,"Bitlis"));
sehirler.insert(pair<int, string>(14,"Bolu"));
sehirler.insert(pair<int, string>(15,"Burdur"));
sehirler.insert(pair<int, string>(16,"Bursa"));
sehirler.insert(pair<int, string>(17,"Canakkale"));
sehirler.insert(pair<int, string>(18,"Cankiri"));
sehirler.insert(pair<int, string>(19,"Corum"));
sehirler.insert(pair<int, string>(20,"Denizli"));
sehirler.insert(pair<int, string>(21,"Diyarbakir"));
sehirler.insert(pair<int, string>(22,"Edirne"));
sehirler.insert(pair<int, string>(23,"Elazig"));
sehirler.insert(pair<int, string>(24,"Erzincan"));
sehirler.insert(pair<int, string>(25,"Erzurum"));
sehirler.insert(pair<int, string>(26,"Eskisehir"));
sehirler.insert(pair<int, string>(27,"Gaziantep"));
sehirler.insert(pair<int, string>(28,"Giresun"));
sehirler.insert(pair<int, string>(29,"Gumushane"));
sehirler.insert(pair<int, string>(30,"Hakkari"));
sehirler.insert(pair<int, string>(31,"Hatay"));
sehirler.insert(pair<int, string>(32,"Isparta"));
sehirler.insert(pair<int, string>(33,"Mersin"));
sehirler.insert(pair<int, string>(34,"Istanbul"));
sehirler.insert(pair<int, string>(35,"Izmir"));
sehirler.insert(pair<int, string>(36,"Kars"));
sehirler.insert(pair<int, string>(37,"Kastamonu"));
sehirler.insert(pair<int, string>(38,"Kayseri"));
sehirler.insert(pair<int, string>(39,"Kırklareli"));
sehirler.insert(pair<int, string>(40,"Kirsehir"));
sehirler.insert(pair<int, string>(41,"Kocaeli"));
sehirler.insert(pair<int, string>(42,"Konya"));
sehirler.insert(pair<int, string>(43,"Kutahya"));
sehirler.insert(pair<int, string>(44,"Malatya"));
sehirler.insert(pair<int, string>(45,"Manisa"));
sehirler.insert(pair<int, string>(46,"Kahramanmaras"));
sehirler.insert(pair<int, string>(47,"Mardin"));
sehirler.insert(pair<int, string>(48,"Mugla"));
sehirler.insert(pair<int, string>(49,"Mus"));
sehirler.insert(pair<int, string>(50,"Nevsehir"));
sehirler.insert(pair<int, string>(51,"Nigde"));
sehirler.insert(pair<int, string>(52,"Ordu"));
sehirler.insert(pair<int, string>(53,"Rize"));
sehirler.insert(pair<int, string>(54,"Sakarya"));
sehirler.insert(pair<int, string>(55,"Samsun"));
sehirler.insert(pair<int, string>(56,"Siirt"));
sehirler.insert(pair<int, string>(57,"Sinop"));
sehirler.insert(pair<int, string>(58,"Sivas"));
sehirler.insert(pair<int, string>(59,"Tekirdag"));
sehirler.insert(pair<int, string>(60,"Tokat"));
sehirler.insert(pair<int, string>(61,"Trabzon"));
sehirler.insert(pair<int, string>(62,"Tunceli"));
sehirler.insert(pair<int, string>(63,"Sanliurfa"));
sehirler.insert(pair<int, string>(64,"Usak"));
sehirler.insert(pair<int, string>(65,"Van"));
sehirler.insert(pair<int, string>(66,"Yozgat"));
sehirler.insert(pair<int, string>(67,"Zonguldak"));
sehirler.insert(pair<int, string>(68,"Aksaray"));
sehirler.insert(pair<int, string>(69,"Bayburt"));
sehirler.insert(pair<int, string>(70,"Karaman"));
sehirler.insert(pair<int, string>(71,"KIrIkkale"));
sehirler.insert(pair<int, string>(72,"Batman"));
sehirler.insert(pair<int, string>(73,"Sirnak"));
sehirler.insert(pair<int, string>(74,"Bartin"));
sehirler.insert(pair<int, string>(75,"Ardahan"));
sehirler.insert(pair<int, string>(76,"Igdir"));
sehirler.insert(pair<int, string>(77,"Yalova"));
sehirler.insert(pair<int, string>(78,"Karabuk"));
sehirler.insert(pair<int, string>(79,"Kilis"));
sehirler.insert(pair<int, string>(80,"Osmaniye"));
sehirler.insert(pair<int, string>(81,"Duzce"));

    cout<<"Baslangic yerinizi giriniz: ";
    cin>>bas;
    cout<<"Bitis yerinizi giriniz: ";
    cin>>bit;
	readFile();
	controlGraph();
	int k;
	if (kontrol[bas][bit]==1)
        cout<<"Sarj istasyonuna gerek yok mesafe:"<<mesafe[bas][bit];
    else
        k = MatrisCarpimi(kontrol,kontrol);
        cout<<"Min istasyon sayisi: "<<k<<"\n";
        
    MatrisCarpimi_SP(k, mesafe);
    char tmp=0;
    cin>>tmp;
}






