<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Frameset//EN">
<HTML><HEAD><TITLE>All-Time Baseball Home</TITLE>
<META http-equiv=Content-Type content="text/html; charset=windows-1252">
<META content="Microsoft FrontPage 4.0" name=GENERATOR>
<META content=FrontPage.Editor.Document name=ProgId>
<meta name="Keywords" content="Sakersoft, All-Time Baseball, computer, 
statistics based game, Babe Ruth, Lou Gehrig, Barry Bonds, Randy Johnson">
<meta name="description" content="Sakersoft's All-Time baseball is a statistics based computer game
that plays teams from the 1901 to the current year.  You choose the teams, lineups 
and pitchers.">
<META content="none, default" name="Microsoft Border"></HEAD><FRAMESET border=0 
frameSpacing=0 rows=95,* cols=800 frameBorder=0><FRAME name=banner marginWidth=0 
marginHeight=0 src="../index_files/banner.htm" noResize scrolling=no 
target="contents"><FRAMESET cols=171,*><FRAME name=contents 
src="index_files/contents1.htm" scrolling=no target="main">
    <FRAME name=main 
src="index_files/main.htm" scrolling="auto">
<%@ Language=VBScript%><%
Dim fso, f, ts
Dim line
Set fso = CreateObject("Scripting.FileSystemObject")

If fso.FileExists ("hits.log") Then
    fso.OpenTextFile "hits.log"
Else
    fso.CreateTextFile "hits.log"
End If

Set f = fso.GetFile("hits.log")
Set ts = f.OpenAsTextStream(8, -2)
ts.WriteLine "alltime.asp accessed on " & Date & "  " & Time & " by " & Request.ServerVariables("http_referer")
ts.Close %>
</FRAMESET><NOFRAMES>
  <body>

  <p>This page uses frames, but your browser doesn't support them.</p>

  </body>
  </NOFRAMES></FRAMESET></HTML>