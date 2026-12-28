# imagens.ps1 PASTA_SAIDA replay,replay : pixels diferentes entre o Recomp e o port;
# pior.png de cada replay: Recomp, port e a diferenca do quadro mais distante
param([string]$root,[string]$list)
Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @'
using System;using System.IO;using System.Drawing;
public static class V{
 static int P(byte[] b,int i,int j){int o=(j*1024+i)*2;return b[o]|b[o+1]<<8;}
 static int D(int p,int q){int m=0;for(int k=0;k<15;k+=5)m=Math.Max(m,Math.Abs((p>>k&31)-(q>>k&31)));return m;}
 static int[] Load(string f){byte[] b=File.ReadAllBytes(f);int w=BitConverter.ToInt32(b,18),h=BitConverter.ToInt32(b,22),off=BitConverter.ToInt32(b,10),row=(w*3+3)/4*4;var r=new int[320*240];for(int j=0;j<240;j++)for(int i=0;i<320;i++){int x=(2*i+1)*w/640,y=(2*j+1)*h/480,o=off+(h-1-y)*row+x*3;r[j*320+i]=b[o+2]>>3|b[o+1]>>3<<5|b[o]>>3<<10;}return r;}
 public static double[] Cmp(string a,string b){byte[] x=File.ReadAllBytes(a);int[] y=Load(b);double best=1e9,mean=0;int half=0;for(int h=0;h<2;h++){int bad=0;long sum=0;for(int j=0;j<240;j++)for(int i=0;i<320;i++){int p=P(x,i,j+h*240);int d=D(p,y[j*320+i]);sum+=d;if(d<=4)continue;bool ok=false;for(int v=-1;v<2&&!ok;v++)for(int u=-1;u<2&&!ok;u++)if(i+u>=0&&i+u<320&&j+v>=0&&j+v<240&&D(p,y[(j+v)*320+i+u])<=4)ok=true;if(!ok)bad++;}double t=bad/768.0;if(t<best){best=t;half=h;mean=sum/76800.0;}}return new[]{best,mean,half};}
 public static void Pair(string a,string b,int h,string o){byte[] x=File.ReadAllBytes(a);int[] y=Load(b);using(var B=new Bitmap(980,240)){for(int j=0;j<240;j++)for(int i=0;i<320;i++){int p=P(x,i,j+h*240),q=y[j*320+i];B.SetPixel(i,j,C(p));B.SetPixel(330+i,j,C(q));int v=Math.Min(255,D(p,q)*16);B.SetPixel(660+i,j,Color.FromArgb(v,v,v));}B.Save(o);}}
 static Color C(int p){return Color.FromArgb((p&31)*8,(p>>5&31)*8,(p>>10&31)*8);}}
'@
foreach($m in $list.Split(',')){$r=@();foreach($f in Get-ChildItem "$root\$m\port\*.bmp"|sort Name){$c="$root\$m\c.cap.$($f.BaseName).vram";if(Test-Path $c){$t=[V]::Cmp($c,$f.FullName);$r+=[pscustomobject]@{n=$f.BaseName;t=$t[0];d=$t[1];h=[int]$t[2];a=$c;b=$f.FullName}}}
if($r.Count){$o=@($r|sort t);$w=$o[-1];"{0}: {1} imagens, pixels diferentes: mediana {2:N2}% pior {3:N2}% (quadro {4}); erro medio {5:N2}/31" -f $m,$r.Count,$o[[int][Math]::Floor($r.Count/2)].t,$w.t,$w.n,($r|measure d -Average).Average;[V]::Pair($w.a,$w.b,$w.h,"$root\$m\pior.png")}}
