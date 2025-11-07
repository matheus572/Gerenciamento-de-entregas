#include<stdio.h>
//#include<conio.h>
FILE *arquivo;

typedef struct{
  int cod;
  char nome[50], pao[50];
  float preco;
}LANCHES;

int menu(){
  int opcao;

  printf("\n[1] Cadastrar um lanche");
  printf("\n[2] Listar lanches");
  printf("\n[0] Sair");
  printf("\n-- Escolha uma das opcoes --\n");
  scanf("%d",&opcao);
  return opcao;
}
void limpar_buffer(){
  int i;
  while((i=getchar())!='\n'&&i!=EOF);
}
void inserir(){
  LANCHES ll;
  arquivo=fopen("lanchao.bin","ab+");
  if(arquivo==NULL)
    printf("\nErro ao abrir o arquivo");
  printf("\nCodigo: ");
  scanf("%d",&ll.cod);
  printf("\nNome: ");
  limpar_buffer();
  fgets(ll.nome,sizeof(ll.nome),stdin);
  printf("\nTipo de pao: ");
  fgets(ll.pao,sizeof(ll.pao),stdin);
  printf("Preco: ");
  scanf("%f",&ll.preco);
  fwrite(&ll,sizeof(LANCHES),1,arquivo);
  fclose(arquivo);
}

void listar(){
  LANCHES ll;
  arquivo=fopen("lanchao.bin","rb");
  if(arquivo==NULL)
    printf("\nErro ao abrir o arquivo");
  while(fread(&ll,sizeof(LANCHES),1,arquivo)==1){
    printf("\nCodigo: %d",ll.cod);
    printf("\nNome: %s",ll.nome);
    printf("\nTipo de pao: %s",ll.pao);
    printf("\nPreco: %.2f",ll.preco);
  }
  fclose(arquivo);
}
int main(){
  int opcao;
  LANCHES ll;
  do{
    opcao=menu();
    switch(opcao){
      case 1:inserir();
      break;
      case 2:listar();
      break;
      case 0:printf("Saindo...");
      break;
      default:printf("opcao invalida!");
    }
  }while(opcao!=0);
}
