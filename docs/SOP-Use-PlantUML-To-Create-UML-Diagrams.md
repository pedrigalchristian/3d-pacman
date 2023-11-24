# Create UML Diagams directly on VS Code using Plant UML

## 1. Download VS Code Extension
1.1 Search for "PlantUML" on the Extensions workplace and install.

1.2 (Note) There are extra installations for MacOS, as said in the <b>Requirements</b> section of the PlantUML extension downloaded previously in Step 1.1. For example, I downloaded the following:
```
brew install --cask temurin
brew install graphviz

```

## 2. Learn the syntax 
2.1 Follow this nice [YouTube video](https://www.youtube.com/watch?v=9CLE33qPIvI&t=53s). This [one]((https://www.youtube.com/watch?v=xkwJ9GwgZJU)) is optional.

<p>
Arrows:
<li> <|--  = Inheritance </li>
<li> o--  Aggregation (Association)=  </li>
<li> *--  = Composition (Association) </li>
<li> -->  = Association </li>
<li> ..>  = Dependency </li>
<li> &lt Object &gt  ..> &lt Object &gt : &lt text &gt  = Dependency with <text> </li>
</p>

<p>
Access Specifiers
<li> `+` = public</li>
<li> `#` = protected</li>
<li> `-` = private</li>

2.2 Cheat sheet [here](https://ogom.github.io/draw_uml/plantuml/) and [here](https://blog.anoff.io/puml-cheatsheet.pdf)

2.3 To preview UML diagrams within VS Code, you have to right click on the Editor and select "Preview Current Diagram".

![](../img/preview-uml-diagram.png)


Example:

![](../img/ex-plantuml.png)

