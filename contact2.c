
#include <stdio.h>
#include <string.h>
#include <mysql.h>

MYSQL *con;

void read(char s[], int n) {
    fgets(s,n,stdin);
    s[strcspn(s,"\n")]=0;
}

int valid(char s[],int t) {
    int i;
    if(!strlen(s)) return 0;
    if(t==1)
        for(i=0;s[i];i++)
            if(!((s[i]>='A'&&s[i]<='Z')||(s[i]>='a'&&s[i]<='z')||s[i]==' ')) return 0;
    if(t==2) {
        char *a=strchr(s,'@'), *d=strrchr(s,'.');
        if(!a||!d||a>=d||a==s||d==a+1||!d[1]) return 0;
    }
    if(t==3) {
        if(strlen(s)!=10) return 0;
        for(i=0;s[i];i++) if(s[i]<'0'||s[i]>'9') return 0;
    }
    return 1;
}

void get(char s[],int n,char *p,int t) {
    do {
        printf("%s",p); read(s,n);
        if(!valid(s,t)) printf("Invalid %s!\n",p);
    } while(!valid(s,t));
}

int main() {
    char name[51],email[51],mobile[16],subject[101],msg[201];
    char n[101],e[101],m[31],s[201],v[401],q[1200],in[30];
    char *fields[]={"name","email","mobile","subject","message"};
    int ch,id,f,i;
    MYSQL_RES *res;
    MYSQL_ROW row;

    con=mysql_init(NULL);
    if(!con||!mysql_real_connect(con,"localhost","root","root","contact_db",3306,NULL,0)) {
        printf("Connection Failed!\n"); return 1;
    }
    printf("MySQL Connected!\n");

    do {
        printf("\n===== CONTACT FORM HANDLER =====\n");
        printf("1. Submit Contact\n2. View All Contacts\n3. Search Contact\n4. Update Contact\n5. Delete Contact\n6. Total Contacts\n7. Exit\nChoice: ");
        read(in,30);
        if(sscanf(in,"%d",&ch)!=1) ch=0;

        switch(ch) {
        case 1:
            get(name,51,"Name: ",1);
            get(email,51,"Email: ",2);
            get(mobile,16,"Mobile: ",3);
            get(subject,101,"Subject: ",0);
            get(msg,201,"Message: ",0);

            mysql_real_escape_string(con,n,name,strlen(name));
            mysql_real_escape_string(con,e,email,strlen(email));
            mysql_real_escape_string(con,m,mobile,strlen(mobile));
            mysql_real_escape_string(con,s,subject,strlen(subject));
            mysql_real_escape_string(con,v,msg,strlen(msg));

            snprintf(q,sizeof(q),"INSERT INTO contacts(name,email,mobile,subject,message) VALUES('%s','%s','%s','%s','%s')",n,e,m,s,v);
            if(!mysql_query(con,q)) printf("Contact Saved!\n");
            else printf("Error: %s\n",mysql_error(con));
            break;

        case 2:
            mysql_query(con,"SELECT * FROM contacts");
            res=mysql_store_result(con);
            if(!res) { printf("Error!\n"); break; }
            if(!mysql_num_rows(res)) printf("No Contacts Found!\n");
            while((row=mysql_fetch_row(res))) {
                for(i=0;i<6;i++) printf("%s\n",row[i]?row[i]:"");
                printf("----------------\n");
            }
            mysql_free_result(res);
            break;

        case 3: case 4: case 5:
            printf("Enter ID: "); read(in,30);
            if(sscanf(in,"%d",&id)!=1||id<=0) { printf("Invalid ID!\n"); break; }

            if(ch==3) snprintf(q,sizeof(q),"SELECT * FROM contacts WHERE id=%d",id);

            if(ch==4) {
                printf("\n1. Update Name\n2. Update Email\n3. Update Mobile\n4. Update Subject\n5. Update Message\nChoice: ");
                read(in,30);
                if(sscanf(in,"%d",&f)!=1||f<1||f>5) { printf("Invalid Choice!\n"); break; }

                if(f==1) get(name,51,"New Name: ",1);
                if(f==2) get(email,51,"New Email: ",2);
                if(f==3) get(mobile,16,"New Mobile: ",3);
                if(f==4) get(subject,101,"New Subject: ",0);
                if(f==5) get(msg,201,"New Message: ",0);

                char *val=f==1?name:f==2?email:f==3?mobile:f==4?subject:msg;
                mysql_real_escape_string(con,v,val,strlen(val));
                snprintf(q,sizeof(q),"UPDATE contacts SET %s='%s' WHERE id=%d",fields[f-1],v,id);
            }

            if(ch==5) snprintf(q,sizeof(q),"DELETE FROM contacts WHERE id=%d",id);

            if(!mysql_query(con,q)) {
                if(ch==3) {
                    res=mysql_store_result(con);
                    row=res?mysql_fetch_row(res):NULL;
                    if(row) for(i=0;i<6;i++) printf("%s\n",row[i]?row[i]:"");
                    else printf("Contact Not Found!\n");
                    if(res) mysql_free_result(res);
                } else printf(mysql_affected_rows(con)?"Operation Successful!\n":"Contact Not Found or No Changes!\n");
            } else printf("Error: %s\n",mysql_error(con));
            break;

        case 6:
            mysql_query(con,"SELECT COUNT(*) FROM contacts");
            res=mysql_store_result(con);
            row=res?mysql_fetch_row(res):NULL;
            if(row) printf("Total Contacts: %s\n",row[0]);
            if(res) mysql_free_result(res);
            break;

        case 7: printf("Thank You!\n"); break;
        default: printf("Invalid Choice!\n");
        }
    } while(ch!=7);

    mysql_close(con);
    return 0;
}
