# Scala Programming Reference Guide

Copy a template, replace everything inside `<angle brackets>` with your own names and values, and run it.
Each template is followed by an **Example** taken from your Principles of Programming Languages assignments (Assignments 1 to 5 and the extra practice set), and the later sections show how to **mix and match** several features in one program.

**Placeholder key**

| Placeholder | Meaning |
|---|---|
| `<Object>` | name of your object (match the file name) |
| `<name>` | a variable name you choose |
| `<Type>` | `Int`, `Double`, `String`, `Char`, `Boolean`, `Long` |
| `<expr>` | any expression, e.g. `a + b` |
| `<cond>` | a condition, e.g. `x > 0` |
| `<n>` | a number |
| `<str>` | a String variable |
| `<arr>` | an Array variable |
| `<list>` | a List variable |
| `<map>` | a Map variable |

---

## Table of Contents

1. [Program Structure and Running](#1-program-structure-and-running)
2. [Variables and Types](#2-variables-and-types)
3. [Input and Output](#3-input-and-output)
4. [Operators and Math](#4-operators-and-math)
5. [Conditionals](#5-conditionals)
6. [Loops](#6-loops)
7. [Functions](#7-functions)
8. [Strings](#8-strings)
9. [Arrays](#9-arrays)
10. [Lists](#10-lists)
11. [Maps, Sets and Tuples](#11-maps-sets-and-tuples)
12. [Higher-Order Functions](#12-higher-order-functions)
13. [Pattern Matching](#13-pattern-matching)
14. [Classes and Objects](#14-classes-and-objects)
15. [Common Program Patterns](#15-common-program-patterns)
16. [Mix and Match: Combining Features](#16-mix-and-match-combining-features)
17. [Quick Cheat Sheet](#17-quick-cheat-sheet)
18. [Notes and Common Errors](#18-notes-and-common-errors)

---

## 1. Program Structure and Running

**Basic program**
```scala
import scala.io.StdIn

object <Object> {
  def main(args: Array[String]): Unit = {
    // your code
  }
}
```
Example (Assignment 1, `PositiveNegativeZero.scala`):
```scala
import scala.io.StdIn
object PositiveNegativeZero {
  def main(args: Array[String]): Unit = {
    print("Enter a number: ")
    val num = StdIn.readInt()

    if (num > 0)
      println("Positive Number")
    else if (num < 0)
      println("Negative Number")
    else
      println("Zero")
  }
}
```

**Shorter form with `App`** (no `main` needed; Scala 2 only)
```scala
object <Object> extends App {
  // your code
}
```

**Comments**
```scala
// single line
/* multi
   line */
```

**Compile and run**
```text
scalac <Object>.scala
scala <Object>
```
The object name is what you run, and it should match the file name. If your setup uses Scala CLI: `scala-cli run <Object>.scala`.

[Back to top](#scala-programming-reference-guide)

---

## 2. Variables and Types

**Immutable (cannot change) / mutable (can change)**
```scala
val <name> = <expr>               // immutable
var <name> = <expr>               // mutable
val <name>: <Type> = <expr>       // with explicit type
```
Example (Assignment 1, `Factorial.scala`):
```scala
val num = StdIn.readInt()
var fact = 1
var i = 1
```

**Basic types**
```scala
val a: Int = 10
val b: Long = 10000000000L
val c: Double = 3.14
val d: Boolean = true
val e: Char = 'A'
val f: String = "Scala"
```

**Type conversion**
```scala
<expr>.toInt
<expr>.toDouble
<expr>.toString
<expr>.toLong
<str>.toInt          // String to Int
```
Example (Assignment 1, `AverageRange.scala`):
```scala
val average = sum.toDouble / count
```

**Integer limits**
```scala
Int.MinValue
Int.MaxValue
```
Example (Assignment 1, `SecondMaximum.scala`):
```scala
var second = Int.MinValue
```

**Type of a value**
```scala
<name>.getClass
```

[Back to top](#scala-programming-reference-guide)

---

## 3. Input and Output

**Output**
```scala
println(<expr>)      // with new line
print(<expr>)        // without new line
```

**Join text and values**
```scala
println("Text = " + <name>)
println(s"Text = $<name>")                  // string interpolation
println(s"Sum = ${<name1> + <name2>}")      // expression inside ${ }
println(f"Average = $<name>%.2f")           // 2 decimal places
```
Example:
```scala
println("Average = " + average)
println(s"Average = $average")
println(f"Average = $average%.2f")
```

**Read from keyboard** (`import scala.io.StdIn`)
```scala
val <name> = StdIn.readInt()
val <name> = StdIn.readDouble()
val <name> = StdIn.readLine()        // whole line as String
val <name> = StdIn.readChar()
val <name> = StdIn.readBoolean()
```
Example (Assignment 1, `AverageRange.scala`):
```scala
print("Enter first number: ")
val n1 = StdIn.readInt()
print("Enter second number: ")
val n2 = StdIn.readInt()
```

**Read many numbers on one line**
```scala
val <arr> = StdIn.readLine().split(" ").map(_.toInt)
```
Example:
```scala
println("Enter numbers separated by spaces:")
val arr = StdIn.readLine().split(" ").map(_.toInt)
println(arr.mkString(", "))
```

**Print a collection nicely**
```scala
println(<arr>.mkString(", "))
println(<list>.mkString("[", ", ", "]"))
```
Example (Extra Practice, `NextGreatest.scala`):
```scala
println(arr.mkString(", "))
```

[Back to top](#scala-programming-reference-guide)

---

## 4. Operators and Math

**Arithmetic**: `+`  `-`  `*`  `/`  `%` (remainder)

**Assignment shortcuts**
```scala
<name> += <n>
<name> -= <n>
<name> *= <n>
<name> /= <n>
<name> %= <n>
```
Example (Assignment 2, `Armstrong.scala`):
```scala
temp /= 10
sum += Math.pow(digit, digits).toInt
```

**Comparison**: `==`  `!=`  `>`  `>=`  `<`  `<=`

**Logical**: `&&` (and), `||` (or), `!` (not)

Example (Assignment 1, `LeapYear.scala`):
```scala
if ((year % 400 == 0) || (year % 4 == 0 && year % 100 != 0))
  println("Leap Year")
else
  println("Not a Leap Year")
```

**Math functions**
```scala
Math.pow(<base>, <exp>)      // power (returns Double)
Math.sqrt(<n>)
Math.abs(<n>)
Math.max(<a>, <b>)
Math.min(<a>, <b>)
Math.floor(<n>)
Math.ceil(<n>)
```

**Integer division vs decimal division**
```scala
7 / 2            // 3 (both Int)
7.0 / 2          // 3.5
7.toDouble / 2   // 3.5
```

**Swap two numbers without a third variable**
```scala
<a> = <a> + <b>
<b> = <a> - <b>
<a> = <a> - <b>
```
Example (Assignment 1, `SwapNumbers.scala`):
```scala
a = a + b
b = a - b
a = a - b
```

**Convert number systems**
```scala
Integer.toBinaryString(<n>)
Integer.toOctalString(<n>)
Integer.toHexString(<n>)
Integer.parseInt("<binary_string>", 2)     // binary string to decimal
```
Example (Assignment 2, `NumberConversion.scala`):
```scala
def toBinary(num: Int): String = Integer.toBinaryString(num)
def toOctal(num: Int): String = Integer.toOctalString(num)
```

[Back to top](#scala-programming-reference-guide)

---

## 5. Conditionals

**if / else if / else**
```scala
if (<cond>)
  <statement>
else if (<cond>)
  <statement>
else
  <statement>
```
Example (Assignment 1, `PositiveNegativeZero.scala`): see section 1.

**With braces for several statements**
```scala
if (<cond>) {
  <statement>
  <statement>
} else {
  <statement>
}
```

**`if` as an expression (returns a value)**
```scala
val <name> = if (<cond>) <value1> else <value2>
```
Example (Extra Practice, `LastThreeSum.scala`):
```scala
val result =
  if (arr.isEmpty)
    0
  else if (arr.length < 3)
    arr.sum
  else
    arr.takeRight(3).sum
```

**`match` (like switch)**
```scala
<expr> match {
  case <value1> => <result>
  case <value2> => <result>
  case _        => <default result>
}
```
Example (Assignment 2, `Calculator.scala`):
```scala
val result = op match {
  case '+' => num1 + num2
  case '-' => num1 - num2
  case '*' => num1 * num2
  case '/' =>
    if (num2 != 0) num1 / num2
    else {
      println("Division by zero not possible.")
      return
    }
  case _ =>
    println("Invalid Operator")
    return
}
```

**`match` on a condition (Boolean)**
Example (Assignment 3, `PalindromeString.scala`):
```scala
(str == rev) match {
  case true  => "Palindrome"
  case false => "Not a Palindrome"
}
```

**`match` with a guard (`if` inside a case)**
```scala
<expr> match {
  case x if x > 0 => "Positive"
  case x if x < 0 => "Negative"
  case _          => "Zero"
}
```

**Multiple values in one case**
```scala
<expr> match {
  case 'a' | 'e' | 'i' | 'o' | 'u' => "Vowel"
  case _                           => "Other"
}
```

[Back to top](#scala-programming-reference-guide)

---

## 6. Loops

**while**
```scala
var <i> = <start>
while (<i> <= <end>) {
  <statements>
  <i> += 1
}
```
Example (Assignment 1, `Factorial.scala`):
```scala
var fact = 1
var i = 1
while (i <= num) {
  fact = fact * i
  i += 1
}
```

**do-while (Scala 2 only; removed in Scala 3)**
```scala
var <i> = 0
do {
  <statements>
  <i> += 1
} while (<i> < <n>)
```

**for with `to` (includes end) / `until` (excludes end)**
```scala
for (<i> <- <start> to <end>) { <statements> }
for (<i> <- <start> until <end>) { <statements> }
```
Example (Assignment 2, `PerfectNumber.scala`):
```scala
for (i <- 1 to 5) {
  val num = StdIn.readInt()
  if (isPerfect(num))
    println(num + " is a Perfect Number")
  else
    println(num + " is Not a Perfect Number")
}
```

**Loop over indexes of a collection**
```scala
for (<i> <- 0 until <arr>.length) {
  <arr>(<i>)
}
```
Example (Assignment 5, `MaxMinArray.scala`):
```scala
for (i <- 1 until arr.length) {
  if (arr(i) > max) max = arr(i)
  if (arr(i) < min) min = arr(i)
}
```

**Loop over elements directly**
```scala
for (<item> <- <collection>) { <statements> }
```
Example (Assignment 3, `UpperCaseCount.scala`):
```scala
for (ch <- str) {
  if (ch.isUpper)
    count += 1
}
```

**Step size**
```scala
for (<i> <- 0 to 20 by 5) { ... }        // 0, 5, 10, 15, 20
for (<i> <- 10 to 1 by -1) { ... }       // counting down
```

**Guard (filter inside the loop)**
```scala
for (<i> <- 1 to 20 if <i> % 2 == 0) { ... }
```

**Nested loops**
```scala
for (<i> <- 0 until <n>) {
  for (<j> <- 0 until <n>) {
    <statements>
  }
}
```
Example (Assignment 4, `DuplicateCharacters.scala`):
```scala
for (i <- 0 until str.length) {
  var count = 0
  var alreadyPrinted = false
  for (j <- 0 until i) {
    if (str.charAt(i) == str.charAt(j))
      alreadyPrinted = true
  }
  if (!alreadyPrinted) {
    for (k <- 0 until str.length) {
      if (str.charAt(i) == str.charAt(k))
        count += 1
    }
    if (count > 1)
      println(str.charAt(i) + " -> " + count)
  }
}
```

**for with `yield` (build a new collection)**
```scala
val <name> = for (<i> <- <collection>) yield <expr>
```
Example:
```scala
val squares = for (i <- 1 to 5) yield i * i    // Vector(1, 4, 9, 16, 25)
```

**foreach**
```scala
<collection>.foreach(<item> => println(<item>))
<collection>.foreach(println)
```

[Back to top](#scala-programming-reference-guide)

---

## 7. Functions

**Function with return value**
```scala
def <name>(<param>: <Type>, <param>: <Type>): <ReturnType> = {
  <statements>
  <result expression>       // last line is the returned value
}
```
Example (Assignment 2, `Armstrong.scala`):
```scala
def isArmstrong(num: Int): Boolean = {
  var temp = num
  var digits = 0

  while (temp > 0) {
    digits += 1
    temp /= 10
  }

  temp = num
  var sum = 0

  while (temp > 0) {
    val digit = temp % 10
    sum += Math.pow(digit, digits).toInt
    temp /= 10
  }
  sum == num
}
```

**Function with no return value (`Unit`)**
```scala
def <name>(<param>: <Type>): Unit = {
  <statements>
}
```
Example (Assignment 2, `FibonacciSeries.scala`):
```scala
def fibonacci(limit: Int): Unit = {
  var a = 0
  var b = 1
  print("Fibonacci Series: ")
  while (a <= limit) {
    print(a + " ")
    val temp = a + b
    a = b
    b = temp
  }
}
```

**One-line function**
```scala
def <name>(<param>: <Type>): <ReturnType> = <expr>
```
Example (Assignment 2, `NumberConversion.scala`):
```scala
def toBinary(num: Int): String = Integer.toBinaryString(num)
```

**Calling a function**
```scala
<name>(<arg1>, <arg2>)
```
Example:
```scala
if (isArmstrong(num))
  println(num + " is an Armstrong Number")
```

**Early `return` (needs an explicit return type)**
```scala
def <name>(<param>: <Type>): Boolean = {
  if (<cond>)
    return false
  true
}
```
Example (Assignment 2, `SumPrime.scala`):
```scala
def isPrime(num: Int): Boolean = {
  if (num < 2)
    return false

  var i = 2
  while (i <= Math.sqrt(num).toInt) {
    if (num % i == 0)
      return false
    i += 1
  }
  true
}
```

**Default parameter value**
```scala
def <name>(<param>: <Type> = <default>): <ReturnType> = <expr>
```
Example:
```scala
def greet(name: String = "Joel"): String = "Hello, " + name
```

**Recursion**
```scala
def <name>(<n>: Int): Int =
  if (<n> <= 1) 1
  else <n> * <name>(<n> - 1)
```
Example:
```scala
def factorial(n: Int): Long =
  if (n <= 1) 1 else n * factorial(n - 1)
```

**Tail recursion**
```scala
import scala.annotation.tailrec

@tailrec
def <name>(<n>: Int, <acc>: Int = 1): Int =
  if (<n> <= 1) <acc>
  else <name>(<n> - 1, <acc> * <n>)
```

**Anonymous function (lambda)**
```scala
val <name> = (<x>: Int) => <expr>
```
Example:
```scala
val square = (x: Int) => x * x
println(square(5))      // 25
```

**Function as a parameter**
```scala
def <name>(<f>: Int => Int, <x>: Int): Int = <f>(<x>)
```
Example:
```scala
def applyTwice(f: Int => Int, x: Int): Int = f(f(x))
println(applyTwice(_ * 2, 3))     // 12
```

[Back to top](#scala-programming-reference-guide)

---

## 8. Strings

**Create and read**
```scala
val <str> = "Scala"
<str>.length            // number of characters
<str>.charAt(<i>)       // character at index i
<str>(<i>)              // same as charAt
```

**Case and trimming**
```scala
<str>.toUpperCase()
<str>.toLowerCase()
<str>.trim
```
Example (Assignment 3, `UpperCaseCount.scala`):
```scala
println("Lowercase String = " + str.toLowerCase())
```

**Reverse**
```scala
<str>.reverse
```
Example (Assignment 3, `PalindromeString.scala`):
```scala
val rev = str.reverse
```

**Replace**
```scala
<str>.replace('<old_char>', '<new_char>')
<str>.replace("<old_text>", "<new_text>")
<str>.replace("<text>", "")                 // remove text
```
Example (Assignment 3, `ReplaceSpaces.scala` and Assignment 4, `RemoveSubstring.scala`):
```scala
val result = str.replace(' ', '-')
val result2 = str1.replace(str2, "")
```

**Contains / starts / ends / index**
```scala
<str>.contains("<text>")
<str>.startsWith("<text>")
<str>.endsWith("<text>")
<str>.indexOf("<text>")          // -1 if not found
```
Example (Assignment 4, `SearchStringArray.scala`):
```scala
for (item <- arr) {
  if (item.contains(target))
    println(item)
}
```

**Take / drop / substring**
```scala
<str>.take(<n>)                  // first n characters
<str>.drop(<n>)                  // all except first n
<str>.takeRight(<n>)             // last n characters
<str>.dropRight(<n>)
<str>.substring(<start>, <end>)  // end excluded
```
Example (Assignment 3, `RemoveCharacter.scala`):
```scala
val result = str.take(pos) + str.drop(pos + 1)
```

**Split and join**
```scala
<str>.split(" ")                 // Array[String]
<arr>.mkString(" ")              // join with space
```
Example (Assignment 4, `ReverseWords.scala`):
```scala
val words = str.split(" ")
```

**Compare**
```scala
<str1> == <str2>
<str1>.equals(<str2>)
<str1>.equalsIgnoreCase(<str2>)
```

**Concatenate**
```scala
<str1> + <str2>
<str> += "<text>"                // with var
```

**Character checks**
```scala
<ch>.isLetter
<ch>.isDigit
<ch>.isUpper
<ch>.isLower
<ch>.isWhitespace
<ch>.toUpper
<ch>.toLower
```
Example (Assignment 3, `VowelsConsonants.scala`):
```scala
for (ch <- str) {
  if (ch.isLetter) {
    if ("aeiou".contains(ch)) vowels += 1
    else consonants += 1
  }
}
```

**Count a character**
```scala
<str>.count(_ == '<ch>')
```
Example (shorter version of Assignment 3, `CharacterCount.scala`):
```scala
val count = str.count(_ == ch)
```

**Rotation check**
```scala
(<str1> + <str1>).contains(<str2>) && <str1>.length == <str2>.length
```
Example (Assignment 4, `StringRotation.scala`):
```scala
if (str1.length == str2.length && (str1 + str1).contains(str2))
  println("The strings are rotations of each other.")
```

**Check empty**
```scala
<str>.isEmpty
<str>.nonEmpty
```

**Reverse each word, keep word order**
Example (Assignment 4, `ReverseWords.scala`, shorter form):
```scala
val result = str.split(" ").map(_.reverse).mkString(" ")
```

**Build a string character by character**
```scala
var <rev> = ""
var <j> = <str>.length - 1
while (<j> >= 0) {
  <rev> += <str>.charAt(<j>)
  <j> -= 1
}
```

**`StringBuilder`**
```scala
val sb = new StringBuilder
sb.append("<text>")
sb.append(<ch>)
println(sb.toString)
```

[Back to top](#scala-programming-reference-guide)

---

## 9. Arrays

Arrays have a fixed size and are mutable (elements can change).

**Create**
```scala
val <arr> = new Array[Int](<n>)           // n zeros
val <arr> = Array(<v1>, <v2>, <v3>)       // with values
val <arr> = Array.fill(<n>)(<value>)      // n copies of value
```
Example (Assignment 5, `MaxMinArray.scala`):
```scala
val arr = new Array[Int](5)
```

**Read and write an element (round brackets, not square)**
```scala
<arr>(<i>)                  // read
<arr>(<i>) = <value>        // write
```

**Fill from keyboard**
```scala
for (<i> <- 0 until <arr>.length)
  <arr>(<i>) = StdIn.readInt()
```
Example (Assignment 5, `SearchArray.scala`):
```scala
val arr = new Array[Int](5)
println("Enter 5 elements:")
for (i <- 0 until arr.length)
  arr(i) = StdIn.readInt()
```

**Size and checks**
```scala
<arr>.length
<arr>.isEmpty
<arr>.nonEmpty
<arr>.contains(<value>)
<arr>.indexOf(<value>)       // -1 if not found
```

**Sum, max, min, average**
```scala
<arr>.sum
<arr>.max
<arr>.min
<arr>.sum.toDouble / <arr>.length
```
Example (Extra Practice, `ArrayAverage.scala`):
```scala
val sum = arr.sum
val average = sum.toDouble / n
```

**Sum with a loop**
Example (Extra Practice, `ArraySum.scala`):
```scala
var sum = 0
for (i <- arr) {
  sum += i
}
```

**Search for an element (all positions)**
Example (Assignment 5, `SearchArray.scala`):
```scala
var found = false
for (i <- 0 until arr.length) {
  if (arr(i) == key) {
    println("Element found at index " + i)
    found = true
  }
}
if (!found)
  println("Element not found")
```

**Take / drop**
```scala
<arr>.take(<n>)
<arr>.drop(<n>)
<arr>.takeRight(<n>)
<arr>.slice(<from>, <until>)
```
Example (Extra Practice, `LastThreeSum.scala`):
```scala
arr.takeRight(3).sum
```

**Sort and reverse**
```scala
<arr>.sorted                    // ascending
<arr>.sorted.reverse            // descending
<arr>.sortWith(_ > _)           // descending
<arr>.reverse
```

**Print**
```scala
println(<arr>.mkString(", "))
```

**2D array**
```scala
val <grid> = Array.ofDim[Int](<rows>, <cols>)
<grid>(<r>)(<c>) = <value>
```

**Replace each element with the greatest element to its right**
Example (Extra Practice, `NextGreatest.scala`):
```scala
val arr = Array(58, 27, 100, 24, -5, 2, -6)

for (i <- 0 until arr.length - 1) {
  var max = arr(i + 1)
  for (j <- i + 1 until arr.length) {
    if (arr(j) > max) max = arr(j)
  }
  arr(i) = max
}
arr(arr.length - 1) = -1
println(arr.mkString(", "))
```

[Back to top](#scala-programming-reference-guide)

---

## 10. Lists

Lists are **immutable**: operations return a **new** list, so assign the result to a `var` (or another `val`).

**Create**
```scala
val <list> = List(<v1>, <v2>, <v3>)
val <list> = List[Int]()               // empty list
```
Example (Assignment 5, `ListOperations.scala`):
```scala
var list = List(1, 2, 3, 4, 5)
```

**Add elements**
```scala
<list> :+ <value>         // add at end
<value> +: <list>         // add at start
<value> :: <list>         // add at start
<list1> ++ <list2>        // join two lists
```
Example (Assignment 5, `ListOperations.scala`):
```scala
list = list :+ 6
list = list :+ 7
```

**Access**
```scala
<list>(<i>)
<list>.head
<list>.tail
<list>.last
<list>.length
<list>.isEmpty
```

**Filter**
```scala
<list>.filter(<x> => <cond>)
<list>.filter(_ % 2 != 0)         // short form
<list>.filterNot(<x> => <cond>)
```
Example (Assignment 5, `ListOperations.scala`):
```scala
list = list.filter(_ % 2 != 0)
```

**Remove duplicates**
```scala
<list>.distinct
```
Example (Assignment 5, `MergeListsWoI.scala`):
```scala
val merged = (list1 ++ list2 :+ element).distinct
```

**Union / intersection / difference**
```scala
<list1> union <list2>
<list1> intersect <list2>
<list1> diff <list2>
```
Example (Assignment 5, `MergeListsUI.scala`):
```scala
val union = list1 union list2
val intersection = list1 intersect list2
val merged = union :+ element
val result = merged.filterNot(intersection.contains)
```

**Remove by value / by index**
```scala
<list>.filter(_ != <value>)
<list>.zipWithIndex.filter(_._2 != <index>).map(_._1)
<list>.patch(<index>, Nil, 1)
```
Example (Assignment 5, `RemoveElement.scala`, loop version):
```scala
var newList = List[Int]()
for (num <- list) {
  if (num != value)
    newList = newList :+ num
}
```

**Split into even and odd**
Example (Assignment 5, `EvenOddLists.scala`):
```scala
var evenList = List[Int]()
var oddList = List[Int]()

for (num <- arr) {
  if (num % 2 == 0)
    evenList = evenList :+ num
  else
    oddList = oddList :+ num
}
```
Shorter:
```scala
val (evenList, oddList) = arr.toList.partition(_ % 2 == 0)
```

**Keep only elements that appear exactly once**
Example (Assignment 5, `MergeListsRemoveAll.scala`):
```scala
var result = List[Int]()
var i = 0
while (i < merged.length) {
  var count = 0
  var j = 0
  while (j < merged.length) {
    if (merged(i) == merged(j)) count += 1
    j += 1
  }
  if (count == 1) result = result :+ merged(i)
  i += 1
}
```
Shorter:
```scala
val result = merged.filter(x => merged.count(_ == x) == 1)
```

**Palindrome list**
Example (Extra Practice, `Palindrome.scala`):
```scala
if (list == list.reverse)
  println("The list is a palindrome")
else
  println("The list is not a palindrome")
```

**Palindrome list without `reverse` (two pointers)**
Example (Extra Practice, `PalindromeWOR.scala`):
```scala
var palindrome = true
var i = 0
var j = list.length - 1

while (i < j) {
  if (list(i) != list(j))
    palindrome = false
  i += 1
  j -= 1
}
```

**Other useful methods**
```scala
<list>.sum        <list>.max        <list>.min
<list>.contains(<v>)
<list>.indexOf(<v>)
<list>.count(<x> => <cond>)
<list>.sorted
<list>.reverse
<list>.take(<n>)  <list>.drop(<n>)
<list>.mkString(", ")
<list>.toArray
<arr>.toList
```

**Mutable list (`ListBuffer`)**
```scala
import scala.collection.mutable.ListBuffer

val <buf> = ListBuffer[Int]()
<buf> += <value>              // add
<buf> -= <value>              // remove by value
<buf>.remove(<index>)         // remove by index
<buf>(<i>) = <value>          // update
```

[Back to top](#scala-programming-reference-guide)

---

## 11. Maps, Sets and Tuples

**Map (key -> value, immutable by default)**
```scala
val <map> = Map(<key1> -> <value1>, <key2> -> <value2>)
```
Example (Extra Practice, `MaxValueKeys.scala`):
```scala
val map = Map(
  "Red" -> 1,
  "Green" -> 4,
  "Blue" -> 3,
  "Orange" -> 4
)
```

**Read**
```scala
<map>(<key>)                         // error if missing
<map>.get(<key>)                     // Some(value) or None
<map>.getOrElse(<key>, <default>)
<map>.contains(<key>)
<map>.keys
<map>.values
<map>.size
```

**Add / remove (returns a new map)**
```scala
<map> + (<key> -> <value>)
<map> - <key>
<map>.updated(<key>, <value>)
```

**Max value and all keys with that value**
Example (Extra Practice, `MaxValueKeys.scala`):
```scala
val maxValue = map.values.max

val result = map.filter {
  case (key, value) => value == maxValue
}.keySet
```

**Loop over a map**
```scala
for ((<k>, <v>) <- <map>) {
  println(<k> + " -> " + <v>)
}
```

**Mutable map**
```scala
import scala.collection.mutable

val <map> = mutable.Map[String, Int]()
<map>(<key>) = <value>
<map> += (<key> -> <value>)
<map>.remove(<key>)
```

**Count occurrences of each element**
Example (Extra Practice, `ElementCount.scala`):
```scala
val count = list.groupBy(identity).view.mapValues(_.size)
```
Version that works on every Scala version:
```scala
val count = list.groupBy(identity).map { case (k, v) => (k, v.size) }
```

**Set (no duplicates)**
```scala
val <set> = Set(<v1>, <v2>, <v3>)
<set> + <value>
<set> - <value>
<set>.contains(<value>)
<list>.toSet
```

**Tuple**
```scala
val <t> = (<value1>, <value2>)
<t>._1
<t>._2
val (<a>, <b>) = <t>          // unpack
```

**Option (a value that may be missing)**
```scala
val <o>: Option[Int] = Some(5)
val <o>: Option[Int] = None
<o>.getOrElse(0)
<o> match {
  case Some(x) => println(x)
  case None    => println("missing")
}
```

[Back to top](#scala-programming-reference-guide)

---

## 12. Higher-Order Functions

These take a function as an argument and work on Lists, Arrays, and Strings.

| Method | What it does | Example |
|---|---|---|
| `map` | transform every element | `list.map(_ * 2)` |
| `filter` | keep matching elements | `list.filter(_ > 2)` |
| `filterNot` | drop matching elements | `list.filterNot(_ > 2)` |
| `foreach` | do something with each element | `list.foreach(println)` |
| `reduce` | combine all into one | `list.reduce(_ + _)` |
| `foldLeft` | combine with a start value | `list.foldLeft(0)(_ + _)` |
| `exists` | is there at least one match? | `list.exists(_ > 3)` |
| `forall` | do all elements match? | `list.forall(_ > 0)` |
| `find` | first match (Option) | `list.find(_ > 3)` |
| `count` | how many match | `list.count(_ % 2 == 0)` |
| `partition` | split into two lists | `list.partition(_ % 2 == 0)` |
| `groupBy` | group by key | `list.groupBy(_ % 2)` |
| `takeWhile` | take until condition fails | `list.takeWhile(_ < 4)` |
| `flatMap` | map then flatten | `List("a b", "c").flatMap(_.split(" "))` |
| `zip` | pair two lists | `list1.zip(list2)` |
| `sortBy` | sort by a key | `words.sortBy(_.length)` |

**Placeholder `_` shorthand**
```scala
list.map(x => x * 2)       // long form
list.map(_ * 2)            // short form, same thing
```

**Example: sum of squares of even numbers**
```scala
val result = List(1, 2, 3, 4, 5, 6)
  .filter(_ % 2 == 0)
  .map(x => x * x)
  .sum
println(result)        // 56
```

[Back to top](#scala-programming-reference-guide)

---

## 13. Pattern Matching

**Match a value**
```scala
<expr> match {
  case <value1> => <result>
  case <value2> => <result>
  case _        => <default>
}
```
Example (Assignment 2, `Calculator.scala`): see section 5.

**Match with a variable and guard**
```scala
<expr> match {
  case <x> if <x> > 0 => "Positive"
  case <x> if <x> < 0 => "Negative"
  case _              => "Zero"
}
```

**Match a tuple**
```scala
(<a>, <b>) match {
  case (0, 0) => "Origin"
  case (x, 0) => "On x-axis"
  case (0, y) => "On y-axis"
  case _      => "Elsewhere"
}
```

**Match a List**
```scala
<list> match {
  case Nil          => "empty"
  case head :: Nil  => "one element"
  case head :: tail => "many elements"
}
```

**Match on an `Option`**
```scala
<o> match {
  case Some(<x>) => <x>
  case None      => <default>
}
```

**Match on type**
```scala
<value> match {
  case i: Int    => "Int"
  case s: String => "String"
  case _         => "Other"
}
```

**Match a case class** (see section 14 for case classes)
```scala
case class Circle(r: Double)
case class Rectangle(w: Double, h: Double)

<shape> match {
  case Circle(r)       => 3.14 * r * r
  case Rectangle(w, h) => w * h
}
```

**Destructure a Map entry in a lambda**
Example (Extra Practice, `MaxValueKeys.scala`):
```scala
map.filter { case (key, value) => value == maxValue }
```

[Back to top](#scala-programming-reference-guide)

---

## 14. Classes and Objects

**Class**
```scala
class <ClassName>(<param>: <Type>, <param>: <Type>) {
  def <method>(): <ReturnType> = <expr>
}

val <obj> = new <ClassName>(<arg>, <arg>)
<obj>.<method>()
```
Example:
```scala
class Employee(val name: String, val salary: Int) {
  def raise(amount: Int): Int = salary + amount
}

val e = new Employee("Joel", 50000)
println(e.raise(4000))        // 54000
```

**`val` / `var` in constructor** make the parameter a field you can read (`val`) or change (`var`).

**Singleton `object`** (used for `main`, and for utility functions)
```scala
object <Name> {
  def <method>(): <ReturnType> = <expr>
}
<Name>.<method>()
```

**Case class** (automatic `toString`, `equals`, `copy`, pattern matching, no `new` needed)
```scala
case class <Name>(<field>: <Type>, <field>: <Type>)

val <obj> = <Name>(<value>, <value>)
val <copy> = <obj>.copy(<field> = <newValue>)
```
Example:
```scala
case class Point(x: Int, y: Int)
val p = Point(1, 2)
println(p)                     // Point(1,2)
println(p.copy(y = 5))         // Point(1,5)
```

**Trait (like an interface)**
```scala
trait <TraitName> {
  def <method>(): <ReturnType>
}

class <ClassName> extends <TraitName> {
  def <method>(): <ReturnType> = <expr>
}
```

**Inheritance**
```scala
class <Parent>(val <field>: <Type>) {
  def <method>(): String = "parent"
}
class <Child>(<field>: <Type>) extends <Parent>(<field>) {
  override def <method>(): String = "child"
}
```

**Companion object** (same name as the class; holds `apply` and static-like members)
```scala
class <Name>(val <field>: <Type>)
object <Name> {
  def apply(<field>: <Type>): <Name> = new <Name>(<field>)
}
```

[Back to top](#scala-programming-reference-guide)

---

## 15. Common Program Patterns

Small building blocks that appear repeatedly in your assignments. Copy and adapt.

**Sum of digits / reverse a number**
```scala
var temp = <n>
var sum = 0
while (temp > 0) {
  sum += temp % 10
  temp /= 10
}
```

**Count digits**
Example (Assignment 2, `Armstrong.scala`):
```scala
var temp = num
var digits = 0
while (temp > 0) {
  digits += 1
  temp /= 10
}
```

**Check a divisor (perfect number)**
Example (Assignment 2, `PerfectNumber.scala`):
```scala
def isPerfect(num: Int): Boolean = {
  var sum = 0
  var i = 1
  while (i < num) {
    if (num % i == 0)
      sum += i
    i += 1
  }
  sum == num
}
```

**Sum over a range with a filter**
Example (Assignment 2, `SumPrime.scala`):
```scala
var sum = 0
for (i <- 1 to 100) {
  if (isPrime(i))
    sum += i
}
```

**Track the maximum and second maximum**
Example (Assignment 1, `SecondMaximum.scala`):
```scala
var max = a
var second = Int.MinValue

if (b > max) {
  second = max
  max = b
} else if (b > second) {
  second = b
}
```

**Average of a range**
Example (Assignment 1, `AverageRange.scala`):
```scala
var sum = 0
var count = 0
var i = n1
while (i <= n2) {
  sum += i
  count += 1
  i += 1
}
val average = sum.toDouble / count
```

**Find max and min in one pass**
Example (Assignment 5, `MaxMinArray.scala`): see section 6.

**Fibonacci up to a limit**
Example (Assignment 2, `FibonacciSeries.scala`): see section 7.

**Remove an element at an index (with bounds check)**
Example (Assignment 5, `RemoveElement.scala`):
```scala
if (index >= 0 && index < newList.length) {
  var finalList = List[Int]()
  for (i <- 0 until newList.length) {
    if (i != index)
      finalList = finalList :+ newList(i)
  }
  println("After Removing Index: " + finalList)
} else {
  println("Invalid Index")
}
```

**Make two strings equal length from the right, then join**
Example (Assignment 4, `AppendStrings.scala`):
```scala
if (str1.length > str2.length)
  str1 = str1.drop(str1.length - str2.length)
else if (str2.length > str1.length)
  str2 = str2.drop(str2.length - str1.length)

val result = str1 + str2
```

**Validate before using**
```scala
if (<index> >= 0 && <index> < <str>.length) {
  <statements>
} else {
  println("Invalid Position")
}
```

[Back to top](#scala-programming-reference-guide)

---

## 16. Mix and Match: Combining Features

Most programs are a few of the same blocks glued together:

```text
read input  ->  validate  ->  loop / collection method  ->  condition  ->  print result
```

**Read + loop + condition + count**
```scala
import scala.io.StdIn
object <Object> {
  def main(args: Array[String]): Unit = {
    print("Enter a string: ")
    val <str> = StdIn.readLine()

    var count = 0
    for (<ch> <- <str>) {
      if (<ch>.isUpper)
        count += 1
    }
    println("Count = " + count)
  }
}
```
Example (Assignment 3, `UpperCaseCount.scala`): same shape, also prints `str.toLowerCase()`.

**Function + loop + condition (test one number, print for many)**
```scala
import scala.io.StdIn
object <Object> {
  def <check>(<num>: Int): Boolean = {
    <statements>
    <result expression>
  }

  def main(args: Array[String]): Unit = {
    for (<i> <- 1 to <n>) {
      val <num> = StdIn.readInt()
      if (<check>(<num>))
        println(<num> + " is ...")
      else
        println(<num> + " is Not ...")
    }
  }
}
```
Example (Assignment 2, `PerfectNumber.scala`): `check` is `isPerfect`, reads 5 numbers.

**Method chain: filter, map, sum**
```scala
val result = <list>.filter(<x> => <cond>).map(<x> => <expr>).sum
```
Example:
```scala
val total = List(1, 2, 3, 4, 5, 6).filter(_ % 2 == 0).map(x => x * x).sum
println(total)       // 56
```

**Validate input, then compute**
```scala
print("Enter a string: ")
val <str> = StdIn.readLine()

if (<str>.nonEmpty)
  println(<function>(<str>))
else
  println("Empty String")
```
Example (Assignment 3, `PalindromeString.scala`).

**Array + loop + two conditions**
Example (Assignment 5, `MaxMinArray.scala`):
```scala
var max = arr(0)
var min = arr(0)
for (i <- 1 until arr.length) {
  if (arr(i) > max) max = arr(i)
  if (arr(i) < min) min = arr(i)
}
```

**List + user input + merge + dedupe**
Example (Assignment 5, `MergeListsWI.scala`, shortened):
```scala
print("Enter number of elements for List 1: ")
val n1 = StdIn.readInt()
var list1 = List[Int]()
for (i <- 1 to n1) {
  print("Enter element " + i + ": ")
  list1 = list1 :+ StdIn.readInt()
}

val merged = list1 ++ list2 :+ element
println("Final List: " + merged.distinct)
```

**Map + max + filter + keys**
Example (Extra Practice, `MaxValueKeys.scala`):
```scala
val maxValue = map.values.max
val result = map.filter { case (k, v) => v == maxValue }.keySet
println("The keys with the maximum value are: " + result)
```

**String split + map + join**
Example (Assignment 4, `ReverseWords.scala`, short form):
```scala
val result = str.split(" ").map(_.reverse).mkString(" ")
```

**Match + function + early exit**
Example (Assignment 2, `Calculator.scala`): `match` on the operator, with checks for division by zero and invalid operators.

**Collection method instead of a loop (same result, shorter)**

| Loop version | Method version |
|---|---|
| `for (c <- str) if (c == ch) count += 1` | `str.count(_ == ch)` |
| manual sum with `for` | `arr.sum` |
| manual max with `for` | `arr.max` |
| nested loop to find duplicates | `str.groupBy(identity).filter(_._2.length > 1)` |
| build reversed string in a `while` | `str.reverse` |
| build new list with `if (num != value)` | `list.filter(_ != value)` |
| `list == reversed list` loop | `list == list.reverse` |

**Count duplicate characters in one line**
```scala
str.groupBy(identity).filter(_._2.length > 1).foreach { case (c, s) => println(c + " -> " + s.length) }
```

[Back to top](#scala-programming-reference-guide)

---

## 17. Quick Cheat Sheet

| Task | Syntax |
|---|---|
| Immutable / mutable variable | `val x = 1` / `var x = 1` |
| Read int / line | `StdIn.readInt()` / `StdIn.readLine()` |
| Print | `println("Text = " + x)` or `println(s"Text = $x")` |
| If | `if (c) a else b` |
| Switch | `x match { case 1 => ...; case _ => ... }` |
| While | `while (c) { ... }` |
| For (inclusive / exclusive) | `for (i <- 1 to n)` / `for (i <- 0 until n)` |
| Function | `def f(x: Int): Int = x * 2` |
| Array | `new Array[Int](5)` / `Array(1, 2, 3)` |
| Array element | `arr(i)` and `arr(i) = v` |
| List add at end | `list :+ x` |
| List join | `list1 ++ list2` |
| Remove duplicates | `list.distinct` |
| Filter | `list.filter(_ > 2)` |
| Map (transform) | `list.map(_ * 2)` |
| Sum / max / min | `list.sum` / `list.max` / `list.min` |
| String reverse | `str.reverse` |
| String split | `str.split(" ")` |
| String contains | `str.contains("ab")` |
| Map create | `Map("a" -> 1, "b" -> 2)` |
| Join to string | `list.mkString(", ")` |
| Type conversion | `x.toInt`, `x.toDouble`, `x.toString` |
| Compile / run | `scalac File.scala` then `scala Object` |

**Common types**: `Int` `Long` `Double` `Boolean` `Char` `String` `Unit` (no value) `Any` (anything) `Nothing`

**Collections**

| Type | Mutable? | Duplicates? | Ordered? |
|---|---|---|---|
| `Array` | yes (elements) | yes | yes |
| `List` | no | yes | yes |
| `ListBuffer` | yes | yes | yes |
| `Set` | no | no | no |
| `Map` | no | keys unique | no |

[Back to top](#scala-programming-reference-guide)

---

## 18. Notes and Common Errors

1. **Square vs round brackets.** Scala reads array elements with `arr(i)`, not `arr[i]`. Square brackets are for types, e.g. `Array[Int]`.
2. **Missing `import scala.io.StdIn`.** If you use `StdIn.readInt()` without the import you get "not found: value StdIn". Add it at the top of the file.
3. **`val` cannot be reassigned.** Use `var` for anything that changes (counters, sums, results built in a loop).
4. **Lists are immutable.** `list :+ 6` alone does nothing useful; assign it back: `list = list :+ 6` (so `list` must be a `var`).
5. **Object name vs file name.** The object you run must match what you type after `scala`. Two files that each define `object Palindrome` or `object MergeLists` will clash if you compile them together, so give each its own object name.
6. **`return` needs an explicit return type** on a `def`. In `main` (which returns `Unit`) a bare `return` is allowed but is usually better replaced with `if / else`.
7. **`do-while` was removed in Scala 3.** Use `while`, or restructure with a flag.
8. **Integer overflow.** `Int` overflows at about 2.1 billion, so factorial of 13 or more is wrong with `Int`. Use `Long` (or `BigInt`) for large results.
9. **Integer division.** `7 / 2` is `3`. Convert one side first with `.toDouble` when you need decimals.
10. **`to` vs `until`.** `1 to 5` includes 5; `0 until 5` stops at 4. Use `until arr.length` for array indexes.
11. **`mapValues` on a `groupBy` result** needs `.view` in Scala 2.13 and later (`.view.mapValues(...)`), or use `.map { case (k, v) => (k, v.size) }` which works everywhere. In Scala 2.13+ add `.toMap` if you need a real Map instead of a view.
12. **`str.charAt(i)` returns a `Char`, not a `String`.** Compare it with `'a'` (single quotes), not `"a"`.
13. **Single vs double quotes.** `'a'` is a Char; `"a"` is a String.

[Back to top](#scala-programming-reference-guide)
