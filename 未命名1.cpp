#include<stdio.h>
#include<math.h>
#include<time.h>
#include<string.h>
#include<graphics.h>

// 全局变量
int Map[21][21];
int move[8][2]={{0,1},{1,0},{0,-1},{-1,0},{1,1},{-1,-1},{-1,1},{1,-1}};
int x=0,y=0,bout;
// 字体样式结构体
struct TextStyle {
    int size;
    const char* font;
    COLORREF color;
};

// 不同级别的文字样式
const TextStyle TITLE_STYLE = {70, "微软雅黑", RGB(0, 0, 0)};
const TextStyle MENU_STYLE = {50, "微软雅黑", RGB(30, 30, 30)};
const TextStyle BUTTON_STYLE = {40, "微软雅黑", RGB(50, 50, 50)};
const TextStyle INFO_STYLE = {25, "微软雅黑", RGB(80, 80, 80)};
const TextStyle ENFO_STYLE = {100, "微软雅黑", RGB(80, 80,100)};

// 文字渲染函数
void drawText(const char* text, int x, int y, const TextStyle& style) {
    setbkmode(TRANSPARENT);//文字背景透明 
    settextcolor(style.color);
    settextstyle(style.size, 0, style.font);
    outtextxy(x, y, text);
}

// 按钮绘制函数
void drawButton(const char* text, int x, int y, int width, int height, bool isHover) {
    // 绘制按钮背景
    if(isHover) {
        setfillcolor(RGB(230, 230, 230));  // 稍微调暗悬停颜色
    } else {
        setfillcolor(RGB(255, 255, 255));
    }
    solidrectangle(x, y, x + width, y + height);
    
    // 绘制按钮边框
    setlinecolor(RGB(100, 100, 100));
    rectangle(x, y, x + width, y + height);
    
    // 设置文字样式
    settextstyle(MENU_STYLE.size, 0, MENU_STYLE.font);
    settextcolor(isHover ? RGB(0, 0, 0) : RGB(50, 50, 50));
    
    // 计算文字位置并绘制
    int textWidth = textwidth(text);
    int textHeight = textheight(text);
    int textX = x + (width - textWidth) / 2;
    int textY = y + (height - textHeight) / 2;
    
    // 设置文字背景透明
    setbkmode(TRANSPARENT);
    outtextxy(textX, textY, text);
    
    // 添加按钮阴影效果
    if(!isHover) {
        setlinecolor(RGB(200, 200, 200));
        line(x + 1, y + height, x + width, y + height);
        line(x + width, y + 1, x + width, y + height);
    }
}
void menu_bar() {
    initgraph(597, 892);
    loadimage(NULL, "backgroud.png");
    
    // 标题效果
    drawText("五子棋游戏", 160, 50, TITLE_STYLE);
    
    // 主菜单按钮
    drawButton("人机对战", 160, 150, 240, 60, false);
    drawButton("读    档", 160, 220, 240, 60, false);
    drawButton("历史对局", 160, 300, 240, 60, false);
    
    // 添加装饰线
    setlinecolor(RGB(100, 100, 100));
    line(160, 120, 400, 120);
    line(160, 360, 400, 360);
}

void choose() {
    system("cls"); 
    loadimage(NULL, "backgroud.png");
    
    // 标题
    drawText("选择难度", 180, 50, TITLE_STYLE);
    
    // 难度选项按钮
    drawButton("新手难度", 160, 220, 240, 50, false);
    drawButton("初级难度", 160, 270, 240, 50, false);
    drawButton("读    档", 160, 320, 240, 50, false);
    drawButton("历史对局", 160, 390, 240, 50, false);
}

void chessboard(int p) {//p用于记录游戏模式 
    system("cls"); 
    loadimage(NULL, "backgroud.png");
    
    // 绘制棋盘
    setcolor(RGB(50, 50, 50));
    setlinestyle(PS_SOLID, 2);  // 加粗线条
    
    for(int i=1; i<20; i++) {
        line(0, 25*i, 500, 25*i);
        line(25*i, 0, 25*i, 500);
    }
    line(500, 0, 500, 500); 
    line(0, 500, 500, 500); 
    //if(p==1){drawText("悔    棋", 510, 270, INFO_STYLE);
    // 右侧信息区
    drawText("对局模式：新手人机", 510, 130, INFO_STYLE);
    drawText("当前玩家：", 510, 200, INFO_STYLE);
    drawText("回合数", 510, 270, INFO_STYLE);
    drawText("游戏时间：", 510, 340, INFO_STYLE);
    drawText("悔    棋", 510, 410, INFO_STYLE);
    
    // 添加装饰边框
    rectangle(505, 195, 580, 235);  // 回合数框
    rectangle(505, 265, 580, 305);  // 悔棋框
	
}
void White_chess(){
	MOUSEMSG clik_chess;
	while(1){
		int l=0;
		clik_chess=GetMouseMsg();
	    int ChessX=0,ChessY=0;
	    for(int i=1;i<=20;i++){
		    for(int j=1;j<=20;j++){
			    if(abs(clik_chess.x-j*25)<12&&abs(clik_chess.y-i*25)<12){
				    ChessX=j*25;
				    ChessY=i*25;
			    if(clik_chess.uMsg==WM_LBUTTONDOWN&&Map[i][j]==0){
			    	l=1;
			    	x=i,y=j;
			    	Map[i][j]=1;
			    	setfillcolor(WHITE);
				    solidcircle(ChessX,ChessY,10);//画圆 
				    bout++;
			    }	
			    
			    }
		    }
	    }if(l==1)break;
    }
	return;
}
void black_chess(){
	MOUSEMSG clik_chess;
	while(1){
		int l=0;
		clik_chess=GetMouseMsg();
	    int ChessX=0,ChessY=0;
	    for(int i=1;i<=20;i++){
		    for(int j=1;j<=20;j++){
			    if(abs(clik_chess.x-j*25)<12&&abs(clik_chess.y-i*25)<12){
				    ChessX=j*25;
				    ChessY=i*25;
			    if(clik_chess.uMsg==WM_LBUTTONDOWN&&Map[i][j]==0){
			    	l=1;
			    	x=i,y=j;
			    	Map[i][j]=2;
			    	setfillcolor(BLACK);
				    solidcircle(ChessX,ChessY,10);//画圆 
				    bout++;
			    }	
			    }
		    }
	    }
		if(l==1)break;
    }
	return;
	
}
//玩家选择棋子颜色 
int choose_color() {
    system("cls");
    loadimage(NULL, "backgroud.png");
    
    // 绘制标题
    drawText("棋子选择", 180, 50, TITLE_STYLE);
    
    // 初始绘制按钮
    drawButton("白    棋", 160, 220, 240, 50, false);
    drawButton("黑    棋", 160, 280, 240, 50, false);
    
    // 添加棋子预览
    setfillcolor(WHITE);
    solidcircle(450, 245, 20);  // 白棋预览
    setfillcolor(BLACK);
    solidcircle(450, 305, 20);  // 黑棋预览
    
    MOUSEMSG clik_color;
    while(1) {
        clik_color = GetMouseMsg();
        
        // 检测按钮悬停（修正坐标范围）
        bool isHover1 = (clik_color.x > 160 && clik_color.x < 400 && 
                        clik_color.y > 220 && clik_color.y < 270);
        
        bool isHover2 = (clik_color.x > 160 && clik_color.x < 400 && 
                        clik_color.y > 280 && clik_color.y < 330);
        
        // 处理悬停效果
        if(isHover1) {
            drawButton("白    棋", 160, 220, 240, 50, true);
            // 重绘预览
            setfillcolor(WHITE);
            solidcircle(450, 245, 20);
        } else {
            drawButton("白    棋", 160, 220, 240, 50, false);
        }
        
        if(isHover2) {
            drawButton("黑    棋", 160, 280, 240, 50, true);
            // 重绘预览
            setfillcolor(BLACK);
            solidcircle(450, 305, 20);
        } else {
            drawButton("黑    棋", 160, 280, 240, 50, false);
        }
        
        // 处理点击事件
        if(clik_color.uMsg == WM_LBUTTONDOWN) {
            if(isHover1) {
                return 2;  // 选择白棋
            }
            if(isHover2) {
                return 1;  // 选择黑棋
            }
        }
    }
}
//游戏胜负判定 
int game_over(){
  //黑棋
  for(int i=1;i<=20;i++){
  	for(int p=1;p<=20;p++){
  		if(Map[i][p]==2){
  			for(int l=0;l<8;l++){
  				int a=i,b=p,v=0;
  				while(Map[a][b]==2){
  					v++;
  					a+=move[l][0];
  					b+=move[l][1];
  					if(v==5){
  						drawText("黑棋胜利", 100, 500, ENFO_STYLE);
  						return 1;
					  }
				  }
			  }
		  }
	  }
  } 
  for(int i=1;i<=20;i++){
  	for(int p=1;p<=20;p++){
  		if(Map[i][p]==1){
  			for(int l=0;l<8;l++){
  				int a=i,b=p,v=0;
  				while(Map[a][b]==1){
  					v++;
  					a+=move[l][0];
  					b+=move[l][1];
  					if(v==5){
  						drawText("白棋胜利", 100, 500, ENFO_STYLE);
  						return 2; 
					  }
				  }
			  }
		  }
	  }
  } return 0;
} 
//新手AI
void AI_beginner(int color){
	if(color==2){
	for(int i=1;i<=20;i++){
		for(int p=1;p<=20;p++){
			if(Map[i][p]==1){
				for(int k=0;k<8;k++){
					int v=0;
					int a=i,b=p;
					while(Map[a][b]==1){
						v++;
						a+=move[k][0];
			  	        b+=move[k][1];
			  	        if(a < 1 || a > 20 || b < 1 || b > 20) break;
						if(v==4&&Map[a][b]==0){
							Map[a][b]=2;
			             	setfillcolor(BLACK);
				            solidcircle(b*25,a*25,10);
				            bout++;
				            return;
						}
			        }
				}
			}
		}
    } 
	for(int i=1;i<=20;i++){
		for(int p=1;p<=20;p++){
			if(Map[i][p]==1){
				for(int k=0;k<8;k++){
					int a=i,b=p;
					int v=0;
					while(Map[a][b]==1){
						v++;
						a+=move[k][0];
			  	        b+=move[k][1];
			  	        if(a < 1 || a > 20 || b < 1 || b > 20) continue;
						if(v==3&&Map[a][b]==0){
							Map[a][b]=2;
			             	setfillcolor(BLACK);
				            solidcircle(b*25,a*25,10);
				            bout++;
				            return ;
						}
			        }
				}
			}
		}
    }
     while(1){
     	int h=rand();
     	int l=h%8;
     	int a=x;int b=y;
     	if(x==0&&y==0)a=b=10;
		a+=move[l][0];
		b+=move[l][1];
		if(a < 1 || a > 20 || b < 1 || b > 20) continue;
		if(Map[a][b]==0){
			Map[a][b]=2;
			setfillcolor(BLACK);
			solidcircle(b*25,a*25,10);
			bout++;
			return;
				}
			}  
		}
  else if(color==1){
  	for(int i=1;i<=20;i++){
		for(int p=1;p<=20;p++){
			if(Map[i][p]==2){
				for(int k=0;k<8;k++){
					int v=0;
					int a=i,b=p;
					while(Map[a][b]==2){
						v++;
						a+=move[k][0];
			  	        b+=move[k][1];
			  	        if(a < 1 || a > 20 || b < 1 || b > 20) break;
						if(v==4&&Map[a][b]==0){
							Map[a][b]=1;
			             	setfillcolor(WHITE);
				            solidcircle(b*25,a*25,10);
				            bout++;
				            return;
						}
			        }
				}
			}
		}
    } 
	for(int i=1;i<=20;i++){
		for(int p=1;p<=20;p++){
			if(Map[i][p]==2){
				for(int k=0;k<8;k++){
					int a=i,b=p;
					int v=0;
					while(Map[a][b]==2){
						v++;
						a+=move[k][0];
			  	        b+=move[k][1];
			  	        if(a < 1 || a > 20 || b < 1 || b > 20) continue;
						if(v==3&&Map[a][b]==0){
							Map[a][b]=2;
			             	setfillcolor(WHITE);
				            solidcircle(b*25,a*25,10);
				            bout++;
				            return ;
						}
			        }
				}
			}
		}
    }
     while(1){
     	int h=rand();
     	int l=h%8;
     	int a=x;int b=y;
     	if(x==0&&y==0)a=b=10;
		a+=move[l][0];
		b+=move[l][1];
		if(a < 1 || a > 20 || b < 1 || b > 20) continue;
		if(Map[a][b]==0){
			Map[a][b]=1;
			setfillcolor(WHITE);
			solidcircle(b*25,a*25,10);
			bout++;
			return;
				}
			}  
  	
  }		
}
//初级AI 
void AI_elementary(int color){
	if(color==2){
	//防四 
	for(int i=1;i<=20;i++){
		for(int p=1;p<=20;p++){
			if(Map[i][p]==1){
				for(int k=0;k<8;k++){
					int v=0;
					int a=i,b=p;
					while(Map[a][b]==1){
						v++;
						a+=move[k][0];
			  	        b+=move[k][1];
			  	        if(a < 1 || a > 20 || b < 1 || b > 20) break;
						if(v==4&&Map[a][b]==0){
							Map[a][b]=2;
			             	setfillcolor(BLACK);
				            solidcircle(b*25,a*25,10);
				            bout++;
				            return;
						}
			        }
				}
			}
		}
    }
    //防三 
	for(int i=1;i<=20;i++){
		for(int p=1;p<=20;p++){
			if(Map[i][p]==1){
				for(int k=0;k<8;k++){
					int a=i,b=p;
					int v=0;
					while(Map[a][b]==1){
						v++;
						a+=move[k][0];
			  	        b+=move[k][1];
			  	        if(a < 1 || a > 20 || b < 1 || b > 20) continue;
						if(v==3&&Map[a][b]==0){
							Map[a][b]=2;
			             	setfillcolor(BLACK);
				            solidcircle(b*25,a*25,10);
				            return ;
						}
			        }
				}
			}
		}
    }
    //防跳活三
    for(int i=1;i<=20;i++){
		for(int p=1;p<=20;p++){
			if(Map[i][p]==1){
				for(int k=0;k<8;k++){
					int a=i,b=p;
					int v=0;
					int q=move[k][0];
					int j=move[k][1];
					while(Map[a][b]==1&&v<3){
						v++;
						a+=q;
			  	        b+=j;
			  	        if(a < 1 || a > 20 || b < 1 || b > 20) break;
						if(v==2&&Map[a+q][b+j]==1&&Map[a][b]==0){
							Map[a][b]=2;
			             	setfillcolor(BLACK);
				            solidcircle(b*25,a*25,10);
				            return ;
						}
			        }
				}
			}
		}
    }
    //攻五 
    for(int i=1;i<=20;i++){
		for(int p=1;p<=20;p++){
			if(Map[i][p]==2){
				for(int k=0;k<8;k++){
					int a=i,b=p;
					int v=0;
					while(Map[a][b]==2){
						v++;
						a+=move[k][0];
			  	        b+=move[k][1];
			  	        if(a < 1 || a > 20 || b < 1 || b > 20) continue;
						if(v==4&&Map[a][b]==0){
							Map[a][b]=2;
			             	setfillcolor(BLACK);
				            solidcircle(b*25,a*25,10);
				            return ;
						}
			        }
				}
			}
		}
    } 
	//攻四 
    for(int i=1;i<=20;i++){
		for(int p=1;p<=20;p++){
			if(Map[i][p]==2){
				for(int k=0;k<8;k++){
					int a=i,b=p;
					int v=0;
					while(Map[a][b]==2){
						v++;
						a+=move[k][0];
			  	        b+=move[k][1];
			  	        if(a < 1 || a > 20 || b < 1 || b > 20) continue;
						if(v==3&&Map[a][b]==0){
							Map[a][b]=2;
			             	setfillcolor(BLACK);
				            solidcircle(b*25,a*25,10);
				            return ;
						}
			        }
				}
			}
		}
    }
    //攻三 
	for(int i=1;i<=20;i++){
		for(int p=1;p<=20;p++){
			if(Map[i][p]==2){
				for(int k=0;k<8;k++){
					int a=i,b=p;
					int v=0;
					while(Map[a][b]==2){
						v++;
						a+=move[k][0];
			  	        b+=move[k][1];
			  	        if(a < 1 || a > 20 || b < 1 || b > 20) continue;
						if(v==2&&Map[a][b]==0){
							Map[a][b]=2;
			             	setfillcolor(BLACK);
				            solidcircle(b*25,a*25,10);
				            return ;
						}
			        }
				}
			}
		}
    }
    while(1){
     	int h=rand();
     	int l=h%8;
     	int a=x;int b=y;
     	if(x==0&&y==0)a=b=10;
		a+=move[l][0];
		b+=move[l][1];
		if(a < 1 || a > 20 || b < 1 || b > 20) continue;
		if(Map[a][b]==0){
			Map[a][b]=2;
			setfillcolor(BLACK);
			solidcircle(b*25,a*25,10);
			bout++;
			return;
				}
			}  
}
if(color==1){
	//防四 
    for(int i=1;i<=20;i++){
		for(int p=1;p<=20;p++){
			if(Map[i][p]==2){
				for(int k=0;k<8;k++){
					int v=0;
					int a=i,b=p;
					while(Map[a][b]==2){
						v++;
						a+=move[k][0];
			  	        b+=move[k][1];
			  	        if(a < 1 || a > 20 || b < 1 || b > 20) break;
						if(v==4&&Map[a][b]==0){
							Map[a][b]=1;
			             	setfillcolor(WHITE);
				            solidcircle(b*25,a*25,10);
				            bout++;
				            return;
						}
			        }
				}
			}
		}
    }
    //防三 
	for(int i=1;i<=20;i++){
		for(int p=1;p<=20;p++){
			if(Map[i][p]==2){
				for(int k=0;k<8;k++){
					int a=i,b=p;
					int v=0;
					while(Map[a][b]==2){
						v++;
						a+=move[k][0];
			  	        b+=move[k][1];
			  	        if(a < 1 || a > 20 || b < 1 || b > 20) continue;
						if(v==3&&Map[a][b]==0){
							Map[a][b]=1;
			             	setfillcolor(WHITE);
				            solidcircle(b*25,a*25,10);
				            return ;
						}
			        }
				}
			}
		}
    }
    //防跳活三(待测试)
    for(int i=1;i<=20;i++){
		for(int p=1;p<=20;p++){
			if(Map[i][p]==2){
				for(int k=0;k<8;k++){
					int a=i,b=p;
					int v=0;
					int q=move[k][0];
					int j=move[k][1];
					while(Map[a][b]==2&&v<3){
						v++;
						a+=q;
			  	        b+=j;
			  	        if(a < 1 || a > 20 || b < 1 || b > 20) continue;
						if(v==2&&Map[a+q][b+j]==2&&Map[a][b]==0){
							Map[a][b]=1;
			             	setfillcolor(WHITE);
				            solidcircle(b*25,a*25,10);
				            return ;
						}
			        }
				}
			}
		}
    }
    //攻五 
    for(int i=1;i<=20;i++){
		for(int p=1;p<=20;p++){
			if(Map[i][p]==1){
				for(int k=0;k<8;k++){
					int a=i,b=p;
					int v=0;
					while(Map[a][b]==1){
						v++;
						a+=move[k][0];
			  	        b+=move[k][1];
			  	        if(a < 1 || a > 20 || b < 1 || b > 20) continue;
						if(v==4&&Map[a][b]==0){
							Map[a][b]=1;
			             	setfillcolor(WHITE);
				            solidcircle(b*25,a*25,10);
				            return ;
						}
			        }
				}
			}
		}
    } 
	//攻四 
    for(int i=1;i<=20;i++){
		for(int p=1;p<=20;p++){
			if(Map[i][p]==1){
				for(int k=0;k<8;k++){
					int a=i,b=p;
					int v=0;
					while(Map[a][b]==1){
						v++;
						a+=move[k][0];
			  	        b+=move[k][1];
			  	        if(a < 1 || a > 20 || b < 1 || b > 20) continue;
						if(v==3&&Map[a][b]==0){
							Map[a][b]=1;
			             	setfillcolor(WHITE);
				            solidcircle(b*25,a*25,10);
				            return ;
						}
			        }
				}
			}
		}
    }
    //攻三 
	for(int i=1;i<=20;i++){
		for(int p=1;p<=20;p++){
			if(Map[i][p]==1){
				for(int k=0;k<8;k++){
					int a=i,b=p;
					int v=0;
					while(Map[a][b]==1){
						v++;
						a+=move[k][0];
			  	        b+=move[k][1];
			  	        if(a < 1 || a > 20 || b < 1 || b > 20) continue;
						if(v==2&&Map[a][b]==0){
							Map[a][b]=1;
			             	setfillcolor(WHITE);
				            solidcircle(b*25,a*25,10);
				            return ;
						}
			        }
				}
			}
		}
    }
    while(1){
     	int h=rand();
     	int l=h%8;
     	int a=x;int b=y;
     	if(x==0&&y==0)a=b=10;
		a+=move[l][0];
		b+=move[l][1];
		if(a < 1 || a > 20 || b < 1 || b > 20) continue;
		if(Map[a][b]==0){
			Map[a][b]=1;
			setfillcolor(WHITE);
			solidcircle(b*25,a*25,10);
			bout++;
			return;
				}
			}  
}
}
//中级AI 
void AI_intermediate(){
	
}
int main() {
	srand(time(NULL));
	bout=0;
    memset(Map, 0, sizeof(Map));
    menu_bar();
    MOUSEMSG clik;
    
    while(1) {
        clik = GetMouseMsg();
        // 检测按钮悬停效果
        bool isHover = (clik.x > 160&& clik.x < 400 && 
                       clik.y >150 && clik.y < 200);
        
        // 点击"人机对战"
        if(isHover && clik.uMsg == WM_LBUTTONDOWN) {
            //选择难度 
			choose();
            while(1) {
                MOUSEMSG clik_choose = GetMouseMsg();
                // 点击"新手难度"
                if(clik_choose.x > 160 && clik_choose.x < 400 &&
                   clik_choose.y > 220 && clik_choose.y < 270 &&
                   clik_choose.uMsg == WM_LBUTTONDOWN) {
                   	int color=choose_color();
					if(color==1){
					    chessboard(1);
                        while(1) {
                        black_chess();
						if(game_over()!=0)break;	
                        AI_beginner(1);
						if(game_over()!=0)break;	  
					}    
                    }
                    if(color==2){
                    	chessboard(1);
                        while(1) {
                        AI_beginner(2);	
                        if(game_over()!=0)break;
                        White_chess();
                        if(game_over()!=0)break;
					 }    	
					}
                }
                
                // 点击"初级难度"
                if(clik_choose.x > 160 && clik_choose.x < 400 &&
                   clik_choose.y > 270 && clik_choose.y < 320 &&
                   clik_choose.uMsg == WM_LBUTTONDOWN) {
                   	int color=choose_color();
                    if(color==1){
					    chessboard(2);
                        while(1) {
                        black_chess();
						if(game_over()!=0)break;	
                        AI_elementary(1);
						if(game_over()!=0)break;	  
					   }    
                    }
                    if(color==2){
                    	chessboard(2);
                        while(1) {
                        AI_elementary(2);	
                        if(game_over()!=0)break;
                        White_chess();
                        if(game_over()!=0)break;
					 }    	
					}
                }
            }
        }
        
        // 如果鼠标位置改变，重绘按钮
        if(isHover) {
            drawButton("人机对战", 160, 150, 240, 60, true);
        }
    }
    
    return 0;
}
/*// 定义棋型评分
const int SCORE_FIVE = 50000;           // 连五
const int SCORE_LIVE_FOUR = 10000;      // 活四
const int SCORE_DOUBLE_FOUR = 5000;     // 双四
const int SCORE_LIVE_THREE = 1000;      // 活三
const int SCORE_SLEEP_FOUR = 500;       // 眠四
const int SCORE_DOUBLE_THREE = 400;     // 双三
const int SCORE_SLEEP_THREE = 100;      // 眠三
const int SCORE_LIVE_TWO = 50;          // 活二
const int SCORE_SLEEP_TWO = 10;         // 眠二

// 方向数组
const int dx[] = {1, 0, 1, 1};  // 横、竖、右斜、左斜
const int dy[] = {0, 1, 1, -1};

// 棋型结构体
struct Pattern {
    int count;      // 连子数
    bool blocked1;  // 一端是否被堵
    bool blocked2;  // 另一端是否被堵
};

// 评估某个位置的分数
int evaluatePoint(int x, int y, int player) {
    int totalScore = 0;
    
    // 检查四个方向
    for(int dir = 0; dir < 4; dir++) {
        Pattern pattern = getPattern(x, y, player, dir);
        totalScore += getPatternScore(pattern);
    }
    
    return totalScore;
}

// 获取某个方向的棋型
Pattern getPattern(int x, int y, int player, int dir) {
    Pattern pattern = {1, false, false};
    int count1 = 0, count2 = 0;
    
    // 向一个方向延伸
    for(int i = 1; i <= 4; i++) {
        int nx = x + dx[dir] * i;
        int ny = y + dy[dir] * i;
        if(nx < 1 || nx > 19 || ny < 1 || ny > 19) {
            pattern.blocked1 = true;
            break;
        }
        if(Map[nx][ny] == player) {
            count1++;
        } else if(Map[nx][ny] == 0) {
            break;
        } else {
            pattern.blocked1 = true;
            break;
        }
    }
    
    // 向相反方向延伸
    for(int i = 1; i <= 4; i++) {
        int nx = x - dx[dir] * i;
        int ny = y - dy[dir] * i;
        if(nx < 1 || nx > 19 || ny < 1 || ny > 19) {
            pattern.blocked2 = true;
            break;
        }
        if(Map[nx][ny] == player) {
            count2++;
        } else if(Map[nx][ny] == 0) {
            break;
        } else {
            pattern.blocked2 = true;
            break;
        }
    }
    
    pattern.count = count1 + count2 + 1;
    return pattern;
}

// 计算棋型分数
int getPatternScore(const Pattern& p) {
    if(p.count >= 5) return SCORE_FIVE;
    
    if(p.count == 4) {
        if(!p.blocked1 && !p.blocked2) return SCORE_LIVE_FOUR;
        if(p.blocked1 || p.blocked2) return SCORE_SLEEP_FOUR;
    }
    
    if(p.count == 3) {
        if(!p.blocked1 && !p.blocked2) return SCORE_LIVE_THREE;
        if(p.blocked1 || p.blocked2) return SCORE_SLEEP_THREE;
    }
    
    if(p.count == 2) {
        if(!p.blocked1 && !p.blocked2) return SCORE_LIVE_TWO;
        if(p.blocked1 || p.blocked2) return SCORE_SLEEP_TWO;
    }
    
    return 0;
}

// 中级AI主函数
void AI_intermediate(GameState& state) {
    int bestScore = -1;
    int bestX = -1, bestY = -1;
    
    // 遍历所有可能的落子位置
    for(int i = 1; i <= 19; i++) {
        for(int j = 1; j <= 19; j++) {
            if(Map[i][j] != 0) continue;
            
            // 模拟落子
            Map[i][j] = 2;  // AI为黑棋
            
            // 评估当前位置
            int score = 0;
            
            // AI进攻分数
            score += evaluatePoint(i, j, 2);
            
            // 防守分数（考虑对手下一步）
            for(int ni = max(1, i-2); ni <= min(19, i+2); ni++) {
                for(int nj = max(1, j-2); nj <= min(19, j+2); nj++) {
                    if(Map[ni][nj] == 0) {
                        score += evaluatePoint(ni, nj, 1) * 0.8;  // 防守权重
                    }
                }
            }
            
            // 位置权重
            score += (10 - abs(i-10) - abs(j-10)) * 10;  // 倾向于下在中间
            
            // 更新最佳位置
            if(score > bestScore) {
                bestScore = score;
                bestX = i;
                bestY = j;
            }
            
            // 撤销模拟
            Map[i][j] = 0;
        }
    }
    
    // 执行最佳落子
    if(bestX != -1 && bestY != -1) {
        Map[bestX][bestY] = 2;
        setfillcolor(BLACK);
        solidcircle(bestY * 25, bestX * 25, 10);
        
        // 记录移动
        Move move = {bestX, bestY, 2};
        moveHistory.push_back(move);
        state.moveCount++;
        state.currentPlayer = 1;
        updateGameInfo(state);
    }
}*/
