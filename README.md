# pipex
---
### Description of "pipex"
#### How to use it.
- make and clean.
```
make
clean
```
- The format expected by pipex.
```
./pipex file1 cmd1 cmd2 file2
``` 
- it must has 4 arguments.
    - **file1**...The comtent will be the input for cmd1.
    - **cmd1**...The shell command with the parameters.  This output is passed to cmd2.
    - **cmd2**...The shell command with the parameters.  This output is written to file2.
    - **file2**...The content will be the output for cmd2.
- For example.
```
./pipex file1 "grep a" "wc -w" file2
file1 の　aが含まれている単語のカウントを file2に書込み。

./pipex file1 "cat -e" "grep $" file2
file1 の全行の末尾に '$'　追加。結果をfile2に書込み。

./pipex file1 "tr a-z A-Z" "wc -c" file2
file1 の内容の小文字を大文字にする。その文字数をfile2に書込み。

./pipex file1 "sort" "rev" file2
file1　の内容を逆に並び替え。結果をfile2に書込み。

./pipex file1 "head -n 5" "tail -n 2" file2
file1　の内容の 先頭から5行目の末尾から2行目を file2に書込み。

./pipex file1 "cut -d ' ' -f1" "sort" file2
file1 の内容から ' 'で区切り、前半を並び替えてfile2に書き込む。（' 'を現状正しく解析できない）
```

---
### Design
#### Main components
- **init_information**...引数で与えられた情報を、プログラムで処理できる形に初期化する。　　この課題では、引数からshell　commandを実行する都合上、path探索もここに含まれている。
- **free_information**...メモリ解放関数。  初期化関数にて最初にメンバ0埋めすることで,  *init_information*の中で、メモリ確保失敗時も呼び出せる。
#### Data flow
![pipexのデータの流れ](images_for_md/datestream_of_pipex.png)
#### Reasons to use dup2.
- **dup2について**　　
    - **書式**...int dup2(int oldfd, int newfd);
    - **機能概要**...oldfdの複製としてnewfdを返す。  既にnewfdが、openされている場合、そのファイルが閉じられて、複製される。
    つまり、関数実行後、newfdがoldfdが指していたファイルを指すようになる。

- このプログラム最終的に、execve();から、shell commandを実行する。  
この時、shell commandの想定しているfdはSIDIN_FILENO,STDOUT_FILENOである。  
しかし、pipeとコマンドの入出力用ファイルのfdはデフォルトで上の2つでないため、これを変更する必要がある。

### Resources
- **resouces1**...man dup2