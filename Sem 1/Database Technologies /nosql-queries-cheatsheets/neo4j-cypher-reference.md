# Neo4j Cypher Query Reference Guide

Copy a template, replace everything inside `<angle brackets>` with your own data, and run it.
Each template is followed by an **Example** taken from your assignments (Library, Song, Employee, Movie and Social Network databases), and the last sections show how to **mix and match** several clauses in one query.

**Placeholder key**

| Placeholder | Meaning |
|---|---|
| `<Label>` | node label, e.g. `Book` |
| `<var>` | a variable name you choose, e.g. `b`, `p`, `r` |
| `<prop>` | a property name, e.g. `name`, `title` |
| `<value>` | a value (string in quotes, number without) |
| `<REL_TYPE>` | relationship type, e.g. `WROTE` |
| `<n>` | a number |
| `<alias>` | output column name |

**Syntax reminder**

```text
(var:Label {prop: value})        node
-[var:REL_TYPE {prop: value}]->  relationship (direction ->)
-[:REL_TYPE]-                    either direction
```

---

## Table of Contents

1. [Create Nodes](#1-create-nodes)
2. [Create Relationships](#2-create-relationships)
3. [Match and Return](#3-match-and-return)
4. [WHERE Filters](#4-where-filters)
5. [Relationship Patterns](#5-relationship-patterns)
6. [DISTINCT, ORDER BY, LIMIT, SKIP](#6-distinct-order-by-limit-skip)
7. [Aggregation](#7-aggregation)
8. [WITH (Chaining Query Parts)](#8-with-chaining-query-parts)
9. [OPTIONAL MATCH](#9-optional-match)
10. [Negation: "Who Hasn't ..."](#10-negation-who-hasnt-)
11. [Maximum / Minimum (Handles Ties)](#11-maximum--minimum-handles-ties)
12. [UNWIND and Lists](#12-unwind-and-lists)
13. [Exact Same Set Comparison](#13-exact-same-set-comparison)
14. [Update and Delete](#14-update-and-delete)
15. [Verification Queries](#15-verification-queries)
16. [Mix and Match: Combining Clauses](#16-mix-and-match-combining-clauses)
17. [Quick Cheat Sheet](#17-quick-cheat-sheet)
18. [Notes](#18-notes)

---

## 1. Create Nodes

**One node**
```cypher
CREATE (:<Label> {<prop>: <value>})
```
Example:
```cypher
CREATE (:Author {name: "J.K. Rowling"})
```

**Node with several properties**
```cypher
CREATE (:<Label> {<prop>: <value>, <prop>: <value>})
```
Example:
```cypher
CREATE (:Publisher {name: "Bloomsbury", city: "Pune"})
```

**Many nodes in one statement (comma separated)**
```cypher
CREATE
(:<Label> {<prop>: <value>}),
(:<Label> {<prop>: <value>}),
(:<Label> {<prop>: <value>});
```
Example (Assignment 6, Library):
```cypher
CREATE
(:Author {name:"J.R.R. Tolkien",city:"Pune"}),
(:Author {name:"George Orwell",city:"Mumbai"}),
(:Author {name:"Frank Herbert",city:"London"}),

(:Book {title:"The Hobbit"}),
(:Book {title:"The Lord of the Rings"}),
(:Book {title:"Dune"});
```

**Node with two labels**
```cypher
CREATE (:<Label1>:<Label2> {<prop>: <value>})
```
Example:
```cypher
CREATE (:Reviewer:Person {name: "Emma"})
```

**`MERGE`: create only if it doesn't already exist**
```cypher
MERGE (:<Label> {<prop>: <value>})
```
Example:
```cypher
MERGE (:Author {name: "Frank Herbert"})
```

[Back to top](#neo4j-cypher-query-reference-guide)

---

## 2. Create Relationships

Relationships are created between two nodes you have already matched.

**Basic relationship**
```cypher
MATCH (<a>:<Label> {<prop>: <value>}), (<b>:<Label> {<prop>: <value>})
CREATE (<a>)-[:<REL_TYPE>]->(<b>);
```
Example (Assignment 5, Library):
```cypher
MATCH (a:Author {name:"J.R.R. Tolkien"}), (b:Book {title:"The Hobbit"})
CREATE (a)-[:WROTE]->(b);
```

**Relationship with a property**
```cypher
MATCH (<a>:<Label> {<prop>: <value>}), (<b>:<Label> {<prop>: <value>})
CREATE (<a>)-[:<REL_TYPE> {<prop>: <value>}]->(<b>);
```
Example (Assignment 5, Social Network):
```cypher
MATCH (p1:Person {name:"John"}), (p2:Person {name:"Alice"})
CREATE (p1)-[:Friend_of {since:2010}]->(p2);
```

**Direction matters**: the arrow goes from the first node to the second.
```cypher
MATCH (b:Book {title:"The Hobbit"}), (p:Publisher {name:"Bloomsbury"})
CREATE (b)-[:PublishedBy]->(p);
```

**Relationship between nodes of the same label**
```cypher
MATCH (<a>:<Label> {<prop>: <value>}), (<b>:<Label> {<prop>: <value>})
CREATE (<a>)-[:<REL_TYPE>]->(<b>);
```
Example (Assignment 5, Movie):
```cypher
MATCH (r1:Reviewer {name:"Alice"}), (r2:Reviewer {name:"Bob"})
CREATE (r1)-[:FOLLOWS]->(r2);
```

**`MERGE` relationship (no duplicates if you run it twice)**
```cypher
MATCH (<a>:<Label> {<prop>: <value>}), (<b>:<Label> {<prop>: <value>})
MERGE (<a>)-[:<REL_TYPE>]->(<b>);
```
Example:
```cypher
MATCH (r:Reader {name:"Alice"}), (b:Book {title:"Dune"})
MERGE (r)-[:Read]->(b);
```

**Create node and relationship together**
```cypher
MATCH (<a>:<Label> {<prop>: <value>})
CREATE (<a>)-[:<REL_TYPE>]->(:<Label> {<prop>: <value>});
```
Example:
```cypher
MATCH (a:Author {name:"Frank Herbert"})
CREATE (a)-[:WROTE]->(:Book {title:"Dune Messiah"});
```

[Back to top](#neo4j-cypher-query-reference-guide)

---

## 3. Match and Return

**All nodes**
```cypher
MATCH (n) RETURN n;
```

**All nodes of one label**
```cypher
MATCH (<var>:<Label>) RETURN <var>;
```
Example:
```cypher
MATCH (b:Book) RETURN b;
```

**Return chosen properties**
```cypher
MATCH (<var>:<Label>) RETURN <var>.<prop>;
```
Example:
```cypher
MATCH (e:Employee) RETURN e.name, e.salary;
```

**Rename output columns with `AS`**
```cypher
MATCH (<var>:<Label>) RETURN <var>.<prop> AS <alias>;
```
Example:
```cypher
MATCH (a:Author) RETURN a.name AS author, a.city AS city;
```

**Match by property**
```cypher
MATCH (<var>:<Label> {<prop>: <value>}) RETURN <var>;
```
Example (Assignment 5, Library, Q(d)):
```cypher
MATCH (p:Publisher {city:"Pune"})
RETURN p.name;
```

**Return all properties of a node**
```cypher
MATCH (<var>:<Label>) RETURN properties(<var>);
```
Example:
```cypher
MATCH (b:Book) RETURN properties(b);
```

[Back to top](#neo4j-cypher-query-reference-guide)

---

## 4. WHERE Filters

**Comparison**
```cypher
MATCH (<var>:<Label>)
WHERE <var>.<prop> > <value>
RETURN <var>;
```
Operators: `=`  `<>`  `>`  `>=`  `<`  `<=`

Example (Assignment 5, Movie, Q(c)):
```cypher
MATCH (m:Movie)
WHERE m.releaseYear > 2010
RETURN m.title;
```

**AND / OR / NOT**
```cypher
MATCH (<var>:<Label>)
WHERE <var>.<prop> > <value> AND <var>.<prop> = <value>
RETURN <var>;
```
Example:
```cypher
MATCH (e:Employee)
WHERE e.salary >= 50000 AND e.salary <= 55000
RETURN e.name, e.salary;
```

**Value in a list (`IN`)**
```cypher
MATCH (<var>:<Label>)
WHERE <var>.<prop> IN [<value>, <value>, <value>]
RETURN <var>;
```
Example (Assignment 6, Library, Q(a)):
```cypher
MATCH (r:Reader)-[:Recommended]->(b:Book)
WHERE b.title IN ["The Lord of the Rings", "The Hobbit", "Dune"]
RETURN DISTINCT r.name AS reader
ORDER BY reader;
```

**Text matching**
```cypher
WHERE <var>.<prop> STARTS WITH "<text>"
WHERE <var>.<prop> ENDS WITH "<text>"
WHERE <var>.<prop> CONTAINS "<text>"
WHERE <var>.<prop> =~ "(?i).*<text>.*"     // regex, case-insensitive
```
Example:
```cypher
MATCH (a:Author)
WHERE a.name STARTS WITH "J"
RETURN a.name;
```

**Compare two nodes' properties**
```cypher
MATCH (<a>:<Label> {<prop>: <value>})-[:<REL_TYPE>]-(<b>:<Label>)
WHERE <b>.<prop> = <a>.<prop>
RETURN <b>.<prop>;
```
Example (Assignment 5, Social Network, Q(c)):
```cypher
MATCH (john:Person {name:"John"})-[:Friend_of]-(f:Person)
WHERE f.birthYear = john.birthYear
RETURN f.name;
```

**Avoid pairing a node with itself / duplicate pairs**
```cypher
WHERE <a>.<prop> < <b>.<prop>
```
Example (Assignment 5, Movie, Q(c)):
```cypher
MATCH (a1:Actor)-[:ACTED_IN]->(m:Movie)<-[:ACTED_IN]-(a2:Actor)
WHERE m.releaseYear > 2010 AND a1.actorId < a2.actorId
RETURN a1.name, a2.name, m;
```

**Not the same node**
```cypher
WHERE <a> <> <b>
```
Example:
```cypher
MATCH (e1:Employee {name:"Joel Guedes"})-[:Has_acquired]->(s:Skillset)<-[:Has_acquired]-(e2:Employee)
WHERE e1 <> e2
RETURN e2.name;
```

**Property exists / is missing**
```cypher
WHERE <var>.<prop> IS NOT NULL
WHERE <var>.<prop> IS NULL
```
Example:
```cypher
MATCH (p:Person)
WHERE p.`Number of books issued` IS NOT NULL
RETURN p.name;
```

**Filter by label**
```cypher
WHERE <var>:<Label>
WHERE NOT <var>:<Label>
```
Example (Assignment 6, Movie, Q(c)):
```cypher
MATCH (r:Reviewer)
WHERE NOT r:Person
RETURN r.name;
```

[Back to top](#neo4j-cypher-query-reference-guide)

---

## 5. Relationship Patterns

**One hop (direction known)**
```cypher
MATCH (<a>:<Label>)-[:<REL_TYPE>]->(<b>:<Label> {<prop>: <value>})
RETURN <a>.<prop>;
```
Example (Assignment 5, Song, Q(a)):
```cypher
MATCH (s:Song)-[:WrittenBy]->(:SongAuthor {name:"Kevin Parker"})
RETURN s.title;
```

**Anonymous node (no variable needed if you don't return it)**
```cypher
MATCH (<a>:<Label>)-[:<REL_TYPE>]->(:<Label> {<prop>: <value>})
RETURN <a>.<prop>;
```
Example (Assignment 5, Library, Q(a)):
```cypher
MATCH (p:Person)-[:IssuedBy]->(:Book {title:"The Hobbit"})
RETURN p.name;
```

**Either direction (no arrowhead)**
```cypher
MATCH (<a>:<Label> {<prop>: <value>})-[:<REL_TYPE>]-(<b>:<Label>)
RETURN <b>.<prop>;
```
Example (Assignment 5, Social Network, Q(a)):
```cypher
MATCH (:Person {name:"John"})-[:Friend_of]-(f:Person)
RETURN f.name;
```

**Return the relationship and its property**
```cypher
MATCH (<a>:<Label> {<prop>: <value>})-[<r>:<REL_TYPE>]-(<b>:<Label>)
RETURN <b>.<prop>, <r>.<prop>;
```
Example (Assignment 5, Social Network, Q(a)):
```cypher
MATCH (:Person {name:"John"})-[r:Friend_of]-(f:Person)
RETURN f.name, r.since;
```

**Filter on a relationship property**
```cypher
MATCH (<a>)-[<r>:<REL_TYPE>]->(<b>)
WHERE <r>.<prop> < <value>
RETURN <a>.<prop>, <b>.<prop>;
```
Example:
```cypher
MATCH (p1:Person)-[r:Friend_of]->(p2:Person)
WHERE r.since < 2012
RETURN p1.name, p2.name, r.since;
```

**Two hops (chain)**
```cypher
MATCH (<a>:<Label>)-[:<REL_1>]->(<b>:<Label>)-[:<REL_2>]->(<c>:<Label>)
RETURN <a>.<prop>, <c>.<prop>;
```
Example (Assignment 5, Social Network, Q(d)):
```cypher
MATCH (:Person {name:"John"})-[:Creates]->(:Timeline {year:2015})-[:Contains]->(m:Message)
RETURN m.content, m.sentOn;
```

**Two nodes sharing a common node ("both ... the same ...")**
```cypher
MATCH (<a>:<Label>)-[:<REL_TYPE>]->(<common>:<Label>)<-[:<REL_TYPE>]-(<b>:<Label>)
RETURN <a>.<prop>, <b>.<prop>;
```
Example (Assignment 6, Employee, Q(a) alternative):
```cypher
MATCH (e1:Employee {name:"Joel Guedes"})-[:Has_acquired]->(s:Skillset)<-[:Has_acquired]-(e2:Employee)
WHERE e1 <> e2
RETURN e2.name AS employee, collect(s.skill) AS sharedSkills
ORDER BY employee;
```

**Same start and end node (a triangle)**
```cypher
MATCH (<a>)-[:<REL_1>]->(<b>)-[:<REL_2>]->(<c>)<-[:<REL_2>]-(<a>)
RETURN <a>, <b>, <c>;
```
Example (Assignment 5, Movie, Q(b)):
```cypher
MATCH p = (r1:Reviewer)-[:FOLLOWS]->(r2:Reviewer)-[:REVIEWED]->(m:Movie)<-[:REVIEWED]-(r1)
RETURN p;
```

**Return the whole path (subgraph)**
```cypher
MATCH <path_var> = (<a>)-[:<REL_TYPE>]->(<b>)
RETURN <path_var>;
```
Example:
```cypher
MATCH p = (a:Actor)-[:ACTED_IN]->(m:Movie)
RETURN p;
```

**Several relationship types (OR)**
```cypher
MATCH (<a>:<Label>)-[:<REL_1>|<REL_2>]->(<b>:<Label>)
RETURN <a>, <b>;
```
Example (Assignment 6, Library, Q(c)):
```cypher
MATCH (a:Author)-[:WROTE]->(b:Book)<-[:Read|IssuedBy]-(r:Reader)
RETURN a.name, b.title, r.name;
```

**Variable-length path (1 to 2 hops)**
```cypher
MATCH (<a>:<Label>)-[:<REL_TYPE>*1..2]->(<b>:<Label>)
RETURN <a>, <b>;
```
Example (Assignment 6, Movie, Q(c)):
```cypher
MATCH (r:Reviewer)-[:FOLLOWS*1..2]->(f:Reviewer)
RETURN r.name, f.name;
```
Other forms: `*` (any length), `*2` (exactly 2), `*2..` (2 or more), `*..3` (up to 3).

**Show everything around a node**
```cypher
MATCH (<var>:<Label> {<prop>: <value>})-[r]-(x)
RETURN <var>, r, x;
```
Example:
```cypher
MATCH (b:Book {title:"The Hobbit"})-[r]-(x)
RETURN b, r, x;
```

[Back to top](#neo4j-cypher-query-reference-guide)

---

## 6. DISTINCT, ORDER BY, LIMIT, SKIP

**DISTINCT**
```cypher
MATCH (...)
RETURN DISTINCT <var>.<prop> AS <alias>;
```
Example:
```cypher
MATCH (r:Reader)-[:Recommended]->(:Book)
RETURN DISTINCT r.name AS reader;
```

**ORDER BY**
```cypher
RETURN <var>.<prop> AS <alias>
ORDER BY <alias> ASC          // or DESC
```
Example (Assignment 6, Library, Q(g)):
```cypher
MATCH (r:Reader)-[:Read]->(b:Book)
WITH r, count(DISTINCT b) AS booksRead
RETURN r.name AS reader, booksRead
ORDER BY booksRead DESC, reader;
```

**LIMIT / SKIP**
```cypher
RETURN <var>.<prop>
ORDER BY <var>.<prop> DESC
SKIP <n>
LIMIT <n>
```
Example:
```cypher
MATCH (e:Employee)
RETURN e.name, e.salary
ORDER BY e.salary DESC
LIMIT 1;
```

**Distinct labels in the database**
```cypher
MATCH (n) RETURN DISTINCT labels(n) AS labels;
```

[Back to top](#neo4j-cypher-query-reference-guide)

---

## 7. Aggregation

Everything in `RETURN` that is **not** an aggregate becomes the grouping key automatically.

**Count**
```cypher
MATCH (<var>:<Label>)-[:<REL_TYPE>]->(:<Label> {<prop>: <value>})
RETURN count(<var>);
```
Example (Assignment 5, Library, Q(b)):
```cypher
MATCH (p:Person)-[:Read]->(:Book {title:"The Hobbit"})
RETURN count(p);
```

**Count per group**
```cypher
MATCH (<a>:<Label>)-[:<REL_TYPE>]->(<g>:<Label>)
RETURN <g>.<prop>, count(<a>);
```
Example (Assignment 5, Employee, Q(c)):
```cypher
MATCH (e:Employee)-[:Works_in]->(d:Department)
RETURN d.name, count(e);
```

**Count distinct**
```cypher
RETURN count(DISTINCT <var>)
```
Example (Assignment 6, Library, Q(d)):
```cypher
MATCH (:Reader {name:"Joel Guedes"})-[:Recommended]->(b:Book)<-[:Read]-(r:Reader)
RETURN b.title AS book, count(DISTINCT r) AS readers
ORDER BY book;
```

**Collect into a list**
```cypher
RETURN <group_var>.<prop>, collect(<var>.<prop>) AS <alias>
```
Example (Assignment 6, Employee, Q(b)):
```cypher
MATCH (d:Department {name:"Software Development"})<-[:Controlled_by]-(p:Project)<-[:Assigned_to]-(e:Employee)-[:Works_in]->(d)
RETURN p.name AS project, collect(DISTINCT e.name) AS employees;
```

**Sum / average / min / max**
```cypher
RETURN sum(<var>.<prop>), avg(<var>.<prop>), min(<var>.<prop>), max(<var>.<prop>)
```
Example:
```cypher
MATCH (e:Employee)-[:Works_in]->(d:Department)
RETURN d.name, sum(e.salary) AS totalSalary, avg(e.salary) AS avgSalary, max(e.salary) AS topSalary;
```

**Size of a list**
```cypher
size(collect(<var>))
```
Example:
```cypher
MATCH (a1:Actor)-[:ACTED_IN]->(m:Movie)<-[:ACTED_IN]-(a2:Actor)
WHERE a1.actorId < a2.actorId
WITH a1, a2, collect(m.title) AS movies
RETURN a1.name, a2.name, size(movies) AS moviesTogether;
```

[Back to top](#neo4j-cypher-query-reference-guide)

---

## 8. WITH (Chaining Query Parts)

`WITH` passes results to the next part of the query. Use it to **filter on an aggregate** (a `WHERE` after `WITH` works like SQL's `HAVING`).

**Filter on a count**
```cypher
MATCH (<a>:<Label>)-[:<REL_TYPE>]->(<b>:<Label>)
WITH <a>, count(DISTINCT <b>) AS <alias>
WHERE <alias> >= <n>
RETURN <a>.<prop>, <alias>;
```
Example (Assignment 6, Library, Q(g), voracious readers):
```cypher
MATCH (r:Reader)-[:Read]->(b:Book)
WITH r, count(DISTINCT b) AS booksRead
WHERE booksRead >= 3
RETURN r.name AS reader, booksRead
ORDER BY booksRead DESC, reader;
```

**Same pattern for "more than N"**
Example (Assignment 6, Social Network, Q(d)):
```cypher
MATCH (p:Person)-[:Belongs_to]->(g:Group)
WITH p, count(DISTINCT g) AS groupCount
WHERE groupCount > 3
RETURN p.name AS person, groupCount;
```

**Update inside a pipeline**
```cypher
MATCH (<a>:<Label> {<prop>: <value>})-[:<REL_TYPE>]->(<b>:<Label>)
WITH <a>, count(<b>) AS total
SET <a>.<new_prop> = total
RETURN <a>.<prop>, <a>.<new_prop>;
```
Example (Assignment 5, Library, Q(c)):
```cypher
MATCH (p:Person {name:"Mr. Joshi"})-[:IssuedBy]->(b:Book)
WITH p, count(b) AS total
SET p.`Number of books issued` = total
RETURN p.name, p.`Number of books issued`;
```

[Back to top](#neo4j-cypher-query-reference-guide)

---

## 9. OPTIONAL MATCH

Works like a SQL left join: keeps the row even when the pattern is missing (the missing part is `null`, and `count()` of it is `0`).

**Template**
```cypher
MATCH (<a>:<Label>)
OPTIONAL MATCH (<a>)-[:<REL_TYPE>]->(<b>:<Label>)
RETURN <a>.<prop>, count(<b>) AS <alias>;
```
Example:
```cypher
MATCH (b:Book)
OPTIONAL MATCH (b)<-[:Read]-(r:Reader)
RETURN b.title, count(DISTINCT r) AS readers
ORDER BY readers DESC;
```

**Optional with a filter on the optional part**
```cypher
MATCH (<a>:<Label>)
OPTIONAL MATCH (<a>)<-[:<REL_1>]-(:<Label>)<-[:<REL_2>]-(<b>:<Label>)
WHERE <b>.<prop> IN [<value>, <value>]
WITH <a>, count(<b>) AS <alias>
WHERE <alias> = 0
RETURN <a>.<prop>;
```
Example (Assignment 6, Library, Q(f)):
```cypher
MATCH (p:Publisher)
OPTIONAL MATCH (p)<-[:PublishedBy]-(:Book)<-[:WROTE]-(a:Author)
WHERE a.city IN ["Pune", "Mumbai"]
WITH p, count(a) AS localAuthorBooks
WHERE localAuthorBooks = 0
RETURN p.name AS publisher
ORDER BY publisher;
```

[Back to top](#neo4j-cypher-query-reference-guide)

---

## 10. Negation: "Who Hasn't ..."

**Node without a relationship**
```cypher
MATCH (<var>:<Label>)
WHERE NOT (<var>)-[:<REL_TYPE>]->(:<Label>)
RETURN <var>.<prop>;
```
Example (Assignment 6, Library, Q(b)):
```cypher
MATCH (r:Reader)
WHERE NOT (r)-[:Recommended]->(:Book)
RETURN r.name AS reader
ORDER BY reader;
```

**Node without a relationship to one specific node**
```cypher
MATCH (<var>:<Label>)
WHERE NOT (<var>)-[:<REL_TYPE>]->(:<Label> {<prop>: <value>})
RETURN <var>.<prop>;
```
Example:
```cypher
MATCH (r:Reader)
WHERE NOT (r)-[:Read]->(:Book {title:"Dune"})
RETURN r.name;
```

**Node without any relationship at all**
```cypher
MATCH (<var>:<Label>)
WHERE NOT (<var>)--()
RETURN <var>;
```
Example:
```cypher
MATCH (t:Translator)
WHERE NOT (t)--()
RETURN t.name;
```

[Back to top](#neo4j-cypher-query-reference-guide)

---

## 11. Maximum / Minimum (Handles Ties)

This is the pattern used in your Assignment 6. It returns **all** rows that tie for the maximum, unlike `ORDER BY ... LIMIT 1`.

**Template**
```cypher
MATCH (<a>:<Label>)-[:<REL_TYPE>]->(<b>:<Label>)
WITH <a>, count(DISTINCT <b>) AS <alias>
WITH max(<alias>) AS <maxAlias>, collect({item: <a>.<prop>, value: <alias>}) AS rows
UNWIND rows AS row
WITH row, <maxAlias>
WHERE row.value = <maxAlias>
RETURN row.item AS <alias>, row.value AS <alias>;
```
(Use `min(...)` instead of `max(...)` for the minimum.)

Example (Assignment 6, Social Network, Q(c), people with the most friends):
```cypher
MATCH (p:Person)-[:Friend_of]-(f:Person)
WITH p, count(DISTINCT f) AS friends
WITH max(friends) AS maxFriends, collect({person:p.name, friends:friends}) AS rows
UNWIND rows AS row
WITH row, maxFriends
WHERE row.friends = maxFriends
RETURN row.person AS person, row.friends AS friends;
```

Example (Assignment 6, Movie, Q(d), movies with the most reviews):
```cypher
MATCH (m:Movie)<-[:REVIEWED]-(r:Reviewer)
WITH m, count(r) AS reviews
WITH max(reviews) AS maxReviews, collect({movie:m.title, reviews:reviews}) AS rows
UNWIND rows AS row
WITH row, maxReviews
WHERE row.reviews = maxReviews
RETURN row.movie AS movie, row.reviews AS reviews;
```

Example (Assignment 6, Song, Q(b), max songs recorded in a studio):
```cypher
MATCH (a:Artist)-[:Performs]->(s:Song)-[:RecordedIn]->(:RecordingStudio {name:"Electric Lady Studios"})
WITH a, count(DISTINCT s) AS songs
WITH max(songs) AS maxSongs, collect({artist:a.name, songs:songs}) AS rows
UNWIND rows AS row
WITH row, maxSongs
WHERE row.songs = maxSongs
RETURN row.artist AS artist, row.songs AS songs
ORDER BY artist;
```

**Quick version when ties don't matter**
```cypher
MATCH (<a>:<Label>)-[:<REL_TYPE>]->(<b>:<Label>)
RETURN <a>.<prop>, count(<b>) AS <alias>
ORDER BY <alias> DESC
LIMIT 1;
```
Example:
```cypher
MATCH (p:Person)-[:Friend_of]-(f:Person)
RETURN p.name, count(DISTINCT f) AS friends
ORDER BY friends DESC
LIMIT 1;
```

[Back to top](#neo4j-cypher-query-reference-guide)

---

## 12. UNWIND and Lists

**UNWIND: turn a list into rows**
```cypher
UNWIND [<value>, <value>, <value>] AS <var>
RETURN <var>;
```
Example:
```cypher
UNWIND ["Python", "Java", "SQL"] AS skill
MATCH (e:Employee)-[:Has_acquired]->(:Skillset {skill: skill})
RETURN skill, collect(e.name) AS employees;
```

**Create many nodes from a list**
```cypher
UNWIND [<value>, <value>] AS <var>
CREATE (:<Label> {<prop>: <var>});
```
Example:
```cypher
UNWIND ["Dune", "Emma", "Neuromancer"] AS t
CREATE (:Book {title: t});
```

**List helpers**
```cypher
size(<list>)                                  // length
<list>[0]                                     // first element
all(x IN <list> WHERE x IN <other_list>)      // every element is in the other list
any(x IN <list> WHERE x = <value>)            // at least one matches
```

[Back to top](#neo4j-cypher-query-reference-guide)

---

## 13. Exact Same Set Comparison

"Employees having exactly the same skills as X": compare the two collected lists, in both size and contents.

**Template**
```cypher
MATCH (<a>:<Label> {<prop>: <value>})-[:<REL_TYPE>]->(<x>:<Label2>)
WITH <a>, collect(<x>) AS list1
MATCH (<b>:<Label>)
WHERE <b> <> <a>
OPTIONAL MATCH (<b>)-[:<REL_TYPE>]->(<y>:<Label2>)
WITH <a>, list1, <b>, collect(<y>) AS list2
WHERE size(list1) = size(list2)
  AND all(item IN list1 WHERE item IN list2)
RETURN <b>.<prop>;
```
Example (Assignment 6, Employee, Q(a)):
```cypher
MATCH (e1:Employee {name:"Joel Guedes"})-[:Has_acquired]->(s:Skillset)
WITH e1, collect(s) AS skills
MATCH (e2:Employee)
WHERE e2 <> e1
OPTIONAL MATCH (e2)-[:Has_acquired]->(s2:Skillset)
WITH e1, skills, e2, collect(s2) AS skills2
WHERE size(skills) = size(skills2)
  AND all(x IN skills WHERE x IN skills2)
RETURN e2.name AS employee;
```

**"Only" pattern: all related nodes must be one specific value**
```cypher
MATCH (<a>:<Label>)-[:<REL_1>]->(<s>:<Label2>)-[:<REL_2>]->(<w>:<Label3>)
WITH <a>, collect(DISTINCT <w>.<prop>) AS <list>
WHERE <list> = ["<value>"]
RETURN <a>.<prop>;
```
Example (Assignment 6, Song, Q(a)):
```cypher
MATCH (a:Artist)-[:Performs]->(s:Song)-[:WrittenBy]->(w:SongAuthor)
WITH a, collect(DISTINCT w.name) AS writers
WHERE writers = ["Kevin Parker"]
RETURN a.name AS artist;
```

[Back to top](#neo4j-cypher-query-reference-guide)

---

## 14. Update and Delete

**Set a property**
```cypher
MATCH (<var>:<Label> {<prop>: <value>})
SET <var>.<prop> = <value>
RETURN <var>;
```
Example:
```cypher
MATCH (e:Employee {name:"Alice"})
SET e.salary = 65000
RETURN e;
```

**Set several properties**
```cypher
MATCH (<var>:<Label> {<prop>: <value>})
SET <var>.<prop> = <value>, <var>.<prop> = <value>
RETURN <var>;
```
Example:
```cypher
MATCH (a:Author {name:"Frank Herbert"})
SET a.city = "Pune", a.country = "India"
RETURN a;
```

**Property name with spaces: use backticks**
```cypher
SET <var>.`<property with spaces>` = <value>
```
Example:
```cypher
MATCH (p:Person {name:"Mr. Joshi"})
SET p.`Number of books issued` = 2
RETURN p;
```

**Increase a number**
```cypher
MATCH (<var>:<Label> {<prop>: <value>})
SET <var>.<prop> = <var>.<prop> + <n>
RETURN <var>;
```
Example:
```cypher
MATCH (e:Employee)
SET e.salary = e.salary + 4000
RETURN e.name, e.salary;
```

**Set a relationship property**
```cypher
MATCH (<a>)-[<r>:<REL_TYPE>]->(<b>)
WHERE <a>.<prop> = <value> AND <b>.<prop> = <value>
SET <r>.<prop> = <value>
RETURN <r>;
```
Example:
```cypher
MATCH (:Person {name:"John"})-[r:Friend_of]->(:Person {name:"Alice"})
SET r.since = 2011
RETURN r;
```

**Add a label**
```cypher
MATCH (<var>:<Label> {<prop>: <value>})
SET <var>:<NewLabel>
RETURN <var>;
```

**Remove a property / label**
```cypher
MATCH (<var>:<Label> {<prop>: <value>})
REMOVE <var>.<prop>
RETURN <var>;

MATCH (<var>:<Label> {<prop>: <value>})
REMOVE <var>:<Label>
RETURN <var>;
```

**Delete a relationship**
```cypher
MATCH (<a>:<Label> {<prop>: <value>})-[<r>:<REL_TYPE>]->(<b>:<Label> {<prop>: <value>})
DELETE <r>;
```
Example:
```cypher
MATCH (:Reader {name:"Bob"})-[r:IssuedBy]->(:Book {title:"Dune"})
DELETE r;
```

**Delete a node (must have no relationships)**
```cypher
MATCH (<var>:<Label> {<prop>: <value>})
DELETE <var>;
```

**Delete a node together with all its relationships**
```cypher
MATCH (<var>:<Label> {<prop>: <value>})
DETACH DELETE <var>;
```
Example:
```cypher
MATCH (t:Translator {name:"Peter"})
DETACH DELETE t;
```

**Delete everything (reset the database before re-running a script)**
```cypher
MATCH (n) DETACH DELETE n;
```

[Back to top](#neo4j-cypher-query-reference-guide)

---

## 15. Verification Queries

Run these after creating each database (from Assignments 4 and 5).

```cypher
// Display all nodes
MATCH (n) RETURN n;

// Display properties of nodes
MATCH (n) RETURN properties(n);

// Display properties of one label
MATCH (b:<Label>) RETURN properties(b);

// Display distinct labels
MATCH (n) RETURN DISTINCT labels(n) AS labels;

// Display node IDs and labels
MATCH (n) RETURN id(n) AS id, labels(n) AS labels;

// Display relationships and their properties
MATCH (a)-[r]->(b)
RETURN type(r) AS relationship, properties(r) AS props, a, b;

// Display all relationship types
CALL db.relationshipTypes();

// Display all labels
CALL db.labels();

// Count nodes and relationships
MATCH (n) RETURN count(n) AS nodes;
MATCH ()-[r]->() RETURN count(r) AS relationships;

// Count nodes per label
MATCH (n) RETURN labels(n) AS label, count(*) AS total;
```

[Back to top](#neo4j-cypher-query-reference-guide)

---

## 16. Mix and Match: Combining Clauses

Every query is built from the same blocks. Snap them together in this order:

```text
MATCH  ->  OPTIONAL MATCH  ->  WHERE  ->  WITH (aggregate)  ->  WHERE  ->  RETURN  ->  ORDER BY  ->  LIMIT
```

**Match + WHERE + IN + DISTINCT + ORDER BY**
```cypher
MATCH (<a>:<Label>)-[:<REL_TYPE>]->(<b>:<Label>)
WHERE <b>.<prop> IN [<value>, <value>]
RETURN DISTINCT <a>.<prop> AS <alias>
ORDER BY <alias>;
```
Example (readers who recommended any of three books, alphabetical):
```cypher
MATCH (r:Reader)-[:Recommended]->(b:Book)
WHERE b.title IN ["The Lord of the Rings", "The Hobbit", "Dune"]
RETURN DISTINCT r.name AS reader
ORDER BY reader;
```

**Two-hop + property filter + aggregate**
```cypher
MATCH (<a>:<Label>)-[:<REL_1>]->(<b>:<Label>)<-[:<REL_2>]-(<c>:<Label>)
WHERE <b>.<prop> > <value>
RETURN <b>.<prop>, count(<c>) AS <alias>
ORDER BY <alias> DESC;
```
Example (how many actors in each movie after 2010):
```cypher
MATCH (a:Actor)-[:ACTED_IN]->(m:Movie)
WHERE m.releaseYear > 2010
RETURN m.title, count(a) AS actors
ORDER BY actors DESC;
```

**Specific start node + shared node + count**
```cypher
MATCH (:<Label> {<prop>: <value>})-[:<REL_1>]->(<b>:<Label>)<-[:<REL_2>]-(<c>:<Label>)
RETURN <b>.<prop>, count(DISTINCT <c>) AS <alias>
ORDER BY <alias> DESC;
```
Example (books recommended by Joel and how many readers read each):
```cypher
MATCH (:Reader {name:"Joel Guedes"})-[:Recommended]->(b:Book)<-[:Read]-(r:Reader)
RETURN b.title AS book, count(DISTINCT r) AS readers
ORDER BY readers DESC;
```

**Three conditions on one chain**
```cypher
MATCH (<a>:<Label> {<prop>: <value>})-[:<REL_1>]->(<b>:<Label>)<-[:<REL_2>]-(<c>:<Label> {<prop>: <value>})
RETURN <b>.<prop> AS <alias>
ORDER BY <alias>;
```
Example (Assignment 6, Song, Q(c)):
```cypher
MATCH (:RecordingCompany {name:"Universal Music"})-[:Finances]->(s:Song)<-[:Performs]-(:Artist {name:"Tame Impala"})
RETURN s.title AS song
ORDER BY song;
```

**Manager chain: node, then department it manages, then its projects**
```cypher
MATCH (:<Label> {<prop>: <value>})-[:<REL_1>]->(<b>:<Label>)<-[:<REL_2>]-(<c>:<Label>)
RETURN <c>.<prop> AS <alias>, <b>.<prop> AS <alias>
ORDER BY <alias>;
```
Example (Assignment 6, Employee, Q(c)):
```cypher
MATCH (:Employee {name:"Schnauder Roist"})-[:Manages]->(d:Department)<-[:Controlled_by]-(p:Project)
RETURN p.name AS project, d.name AS department
ORDER BY project;
```

**Same-node check across two branches (department that controls AND employs)**
```cypher
MATCH (<d>:<Label> {<prop>: <value>})<-[:<REL_1>]-(<p>:<Label>)<-[:<REL_2>]-(<e>:<Label>)-[:<REL_3>]->(<d>)
RETURN <p>.<prop>, collect(DISTINCT <e>.<prop>) AS <alias>;
```
Example (Assignment 6, Employee, Q(b)):
```cypher
MATCH (d:Department {name:"Software Development"})<-[:Controlled_by]-(p:Project)<-[:Assigned_to]-(e:Employee)-[:Works_in]->(d)
RETURN p.name AS project, collect(DISTINCT e.name) AS employees;
```

**Friend of a friend (excluding the starting person)**
```cypher
MATCH (<a>:<Label> {<prop>: <value>})-[:<REL_TYPE>]-(<b>:<Label> {<prop>: <value>})-[:<REL_TYPE>]-(<c>:<Label>)
WHERE <c> <> <a>
RETURN <c>.<prop> AS <alias>
ORDER BY <alias>;
```
Example (Assignment 6, Social Network, Q(b)):
```cypher
MATCH (john:Person {name:"John"})-[:Friend_of]-(tom:Person {name:"Tom"})-[:Friend_of]-(f:Person)
WHERE f <> john
RETURN f.name AS friendOfTom
ORDER BY friendOfTom;
```

**Count through a chain, then take the max**
```cypher
MATCH (<a>:<Label>)-[:<REL_1>]->(:<Label>)-[:<REL_2>]->(<c>:<Label>)
WITH <a>, count(<c>) AS <alias>
WITH max(<alias>) AS <maxAlias>, collect({who: <a>.<prop>, total: <alias>}) AS rows
UNWIND rows AS row
WITH row, <maxAlias>
WHERE row.total = <maxAlias>
RETURN row.who AS <alias>, row.total AS <alias>;
```
Example (Assignment 6, Social Network, Q(a), who created the most timeline messages):
```cypher
MATCH (p:Person)-[:Creates]->(:Timeline)-[:Contains]->(m:Message)
WITH p, count(m) AS messages
WITH max(messages) AS maxMessages, collect({person:p.name, messages:messages}) AS rows
UNWIND rows AS row
WITH row, maxMessages
WHERE row.messages = maxMessages
RETURN row.person AS person, row.messages AS messages;
```

**Pairs appearing together more than once**
```cypher
MATCH (<a>:<Label>)-[:<REL_TYPE>]->(<m>:<Label>)<-[:<REL_TYPE>]-(<b>:<Label>)
WHERE <a>.<prop> < <b>.<prop>
WITH <a>, <b>, collect(<m>.<prop>) AS <list>
WHERE size(<list>) > 1
RETURN <a>.<prop>, <b>.<prop>, <list>;
```
Example (Assignment 6, Movie, Q(a)):
```cypher
MATCH (a1:Actor)-[:ACTED_IN]->(m:Movie)<-[:ACTED_IN]-(a2:Actor)
WHERE a1.actorId < a2.actorId
WITH a1, a2, collect(m.title) AS movies
WHERE size(movies) > 1
RETURN a1.name AS actor1, a2.name AS actor2, movies;
```

**Several MATCH clauses sharing variables (graph view with all parts)**
```cypher
MATCH (<a1>)-[<e1>:<REL_1>]->(<m>)<-[<e2>:<REL_1>]-(<a2>)
WHERE <a1>.<prop> < <a2>.<prop>
MATCH (<a1>)-[<p1>:<REL_2>]->(<r1>)-[<ri1>:<REL_3>]->(<m>)
MATCH (<a2>)-[<p2>:<REL_2>]->(<r2>)-[<ri2>:<REL_3>]->(<m>)
RETURN <a1>, <e1>, <m>, <e2>, <a2>, <p1>, <r1>, <ri1>, <p2>, <r2>, <ri2>;
```
Example (Assignment 6, Movie, Q(b), table version):
```cypher
MATCH (a1:Actor)-[:ACTED_IN]->(m:Movie)<-[:ACTED_IN]-(a2:Actor)
WHERE a1.actorId < a2.actorId
MATCH (a1)-[:PLAYED]->(r1:Role)-[:ROLE_IN]->(m)
MATCH (a2)-[:PLAYED]->(r2:Role)-[:ROLE_IN]->(m)
RETURN m.title AS movie,
       a1.name AS actor1, r1.character AS role1,
       a2.name AS actor2, r2.character AS role2
ORDER BY movie;
```

**Variable-length path + OPTIONAL MATCH + collect (keeps rows with no matches)**
```cypher
MATCH (<a>:<Label>)
OPTIONAL MATCH (<a>)-[:<REL_TYPE>*1..2]->(<b>:<Label>)
RETURN <a>.<prop> AS <alias>, collect(DISTINCT <b>.<prop>) AS <alias>
ORDER BY <alias>;
```
Example (Assignment 6, Movie, Q(c)):
```cypher
MATCH (r:Reviewer)
OPTIONAL MATCH (r)-[:FOLLOWS*1..2]->(f:Reviewer)
RETURN r.name AS reviewer, collect(DISTINCT f.name) AS follows
ORDER BY reviewer;
```

**Negation + label filter + sort**
```cypher
MATCH (<var>:<Label>)
WHERE NOT (<var>)-[:<REL_TYPE>]->(:<Label>) AND <var>.<prop> > <value>
RETURN <var>.<prop>
ORDER BY <var>.<prop>;
```
Example (employees with no project assignment and salary above 50000):
```cypher
MATCH (e:Employee)
WHERE NOT (e)-[:Assigned_to]->(:Project) AND e.salary > 50000
RETURN e.name, e.salary
ORDER BY e.salary;
```

**Create from a MATCH result (build relationships in bulk)**
```cypher
MATCH (<a>:<Label>), (<b>:<Label> {<prop>: <value>})
WHERE <a>.<prop> = <value>
CREATE (<a>)-[:<REL_TYPE>]->(<b>);
```
Example (mark Joel Guedes and Bob as having read Dune):
```cypher
MATCH (r:Reader), (b:Book {title:"Dune"})
WHERE r.name IN ["Joel Guedes", "Bob"]
MERGE (r)-[:Read]->(b);
```

[Back to top](#neo4j-cypher-query-reference-guide)

---

## 17. Quick Cheat Sheet

| Task | Syntax |
|---|---|
| Create node | `CREATE (:<Label> {<prop>: <value>})` |
| Create relationship | `MATCH (a:..),(b:..) CREATE (a)-[:<REL_TYPE>]->(b)` |
| Avoid duplicates | `MERGE (...)` |
| All nodes | `MATCH (n) RETURN n` |
| Filter by property | `MATCH (n:<Label> {<prop>: <value>})` or `WHERE n.<prop> = <value>` |
| Directed / either direction | `-[:R]->` / `-[:R]-` |
| Several types | `-[:R1\|R2]->` |
| Variable length | `-[:R*1..2]->` |
| Path | `MATCH p = (...)-[...]->(...) RETURN p` |
| Count | `RETURN count(x)` / `count(DISTINCT x)` |
| Collect | `RETURN collect(x.<prop>)` |
| Filter an aggregate | `WITH x, count(y) AS c WHERE c > <n>` |
| Left join | `OPTIONAL MATCH` |
| Not exists | `WHERE NOT (x)-[:R]->()` |
| Sort / limit | `ORDER BY c DESC LIMIT <n>` |
| Set property | `SET x.<prop> = <value>` |
| Delete relationship | `MATCH ()-[r:R]->() DELETE r` |
| Delete node + relationships | `DETACH DELETE x` |
| Reset database | `MATCH (n) DETACH DELETE n` |
| Relationship types | `CALL db.relationshipTypes()` |

**Clause order**

| Clause | Purpose |
|---|---|
| `MATCH` | find a pattern |
| `OPTIONAL MATCH` | find a pattern if it exists, otherwise `null` |
| `WHERE` | filter |
| `WITH` | pass (and aggregate) results to the next part |
| `UNWIND` | list to rows |
| `RETURN` | output |
| `ORDER BY` / `SKIP` / `LIMIT` | sort and page |
| `CREATE` / `MERGE` / `SET` / `REMOVE` / `DELETE` | change data |

**Aggregate functions**: `count()` `sum()` `avg()` `min()` `max()` `collect()`

**Useful functions**: `size()` `labels()` `type()` `properties()` `keys()` `id()` `toUpper()` `toLower()` `toInteger()` `coalesce()`

[Back to top](#neo4j-cypher-query-reference-guide)

---

## 18. Notes

1. **Names are case-sensitive.** `Book` and `book` are different labels, and `WROTE` and `Wrote` are different relationship types.
2. **Run `CREATE` scripts once.** Running a `CREATE` block twice makes duplicate nodes and relationships. Use `MERGE` or reset with `MATCH (n) DETACH DELETE n;` first.
3. **`id(n)` values change** every time the data is recreated, so don't rely on them in queries. In Neo4j 5 and later `id()` is deprecated; use `elementId(n)` instead.
4. **Aggregates and grouping.** In `RETURN a.name, count(b)`, the non-aggregated `a.name` is the grouping key automatically. No `GROUP BY` is needed.
5. **`WHERE` after `WITH`** filters on aggregated values (like SQL `HAVING`).
6. **Empty result?** Check the arrow direction, the label spelling, and the property value (`"Pune"` vs `"pune"`).
7. **Pairs of the same label.** Use `a.id < b.id` to stop each pair appearing twice (A-B and B-A) and to stop a node pairing with itself.

[Back to top](#neo4j-cypher-query-reference-guide)
