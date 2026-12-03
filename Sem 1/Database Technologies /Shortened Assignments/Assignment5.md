# Assignment 5 – Neo4j

---

# 1. Library Database

## Create Nodes

```cypher
CREATE
(:Author {name:"J.K. Rowling"}),
(:Author {name:"George Orwell"}),
(:Author {name:"J.R.R. Tolkien"}),

(:Person {name:"Mr. Joshi"}),
(:Person {name:"Alice"}),
(:Person {name:"Bob"}),

(:Reviewer {name:"David"}),
(:Reviewer {name:"Emma"}),
(:Reviewer {name:"Frank"}),

(:Translator {name:"John"}),
(:Translator {name:"Mary"}),
(:Translator {name:"Peter"}),

(:Supplier {name:"BookWorld"}),
(:Supplier {name:"ReadMore"}),
(:Supplier {name:"PageTurner"}),

(:Publisher {name:"Bloomsbury",city:"Pune"}),
(:Publisher {name:"Penguin",city:"Mumbai"}),
(:Publisher {name:"HarperCollins",city:"Pune"}),

(:Book {title:"The Hobbit"}),
(:Book {title:"1984"}),
(:Book {title:"Harry Potter"});
```

## Create Relationships

```cypher
MATCH (a:Author {name:"J.R.R. Tolkien"}), (b:Book {title:"The Hobbit"})
CREATE (a)-[:WROTE]->(b);

MATCH (a:Author {name:"George Orwell"}), (b:Book {title:"1984"})
CREATE (a)-[:WROTE]->(b);

MATCH (b:Book {title:"The Hobbit"}), (p:Publisher {name:"Bloomsbury"})
CREATE (b)-[:PublishedBy]->(p);

MATCH (s:Supplier {name:"BookWorld"}), (b:Book {title:"1984"})
CREATE (s)-[:Supplies]->(b);

MATCH (p:Person {name:"Mr. Joshi"}), (b:Book {title:"The Hobbit"})
CREATE (p)-[:IssuedBy]->(b);

MATCH (p:Person {name:"Alice"}), (b:Book {title:"The Hobbit"})
CREATE (p)-[:IssuedBy]->(b);

MATCH (p:Person {name:"Bob"}), (b:Book {title:"1984"})
CREATE (p)-[:IssuedBy]->(b);

MATCH (p:Person {name:"Bob"}), (b:Book {title:"The Hobbit"})
CREATE (p)-[:Read]->(b);

MATCH (p:Reviewer {name:"David"}), (b:Book {title:"The Hobbit"})
CREATE (p)-[:ReviewedBy]->(b);

MATCH (p:Translator {name:"John"}), (b:Book {title:"Harry Potter"})
CREATE (p)-[:TranslatedBy]->(b);

MATCH (p:Person {name:"Alice"}), (b:Book {title:"1984"})
CREATE (p)-[:Votes]->(b);

MATCH (p:Person {name:"Mr. Joshi"}), (b:Book {title:"Harry Potter"})
CREATE (p)-[:Recommended]->(b);

MATCH (p:Person {name:"Alice"}), (b:Book {title:"1984"})
CREATE (p)-[:ReturnedBy]->(b);
```

## Simple Queries

```cypher
// (a) List all people who have issued the book "The Hobbit"
MATCH (p:Person)-[:IssuedBy]->(:Book {title:"The Hobbit"})
RETURN p.name;

// (b) Count the number of people who have read "The Hobbit"
MATCH (p:Person)-[:Read]->(:Book {title:"The Hobbit"})
RETURN count(p);

// (c) Add property "Number of books issued" for Mr. Joshi and set its value as the count
MATCH (p:Person {name:"Mr. Joshi"})-[:IssuedBy]->(b:Book)
WITH p, count(b) AS total
SET p.`Number of books issued` = total
RETURN p.name, p.`Number of books issued`;

// (d) List the names of publishers from Pune city
MATCH (p:Publisher {city:"Pune"})
RETURN p.name;
```

---

# 2. Song Database

## Create Nodes

```cypher
CREATE
(:Artist {name:"Tame Impala"}),
(:Artist {name:"Artist B"}),
(:Artist {name:"Artist C"}),

(:SongAuthor {name:"Kevin Parker"}),
(:SongAuthor {name:"Ed Sheeran"}),
(:SongAuthor {name:"Taylor Swift"}),

(:RecordingCompany {name:"Universal Music"}),
(:RecordingCompany {name:"Sony Music"}),
(:RecordingCompany {name:"Warner Music"}),

(:RecordingStudio {name:"Wave House"}),
(:RecordingStudio {name:"Studio B"}),
(:RecordingStudio {name:"Studio C"}),

(:Song {title:"Dracula"}),
(:Song {title:"Perfect"}),
(:Song {title:"Anti-Hero"});
```

## Create Relationships

```cypher
MATCH (a:Artist {name:"Tame Impala"}), (s:Song {title:"Dracula"})
CREATE (a)-[:Performs]->(s);

MATCH (a:Artist {name:"Artist B"}), (s:Song {title:"Dracula"})
CREATE (a)-[:Performs]->(s);

MATCH (s:Song {title:"Dracula"}), (a:SongAuthor {name:"Kevin Parker"})
CREATE (s)-[:WrittenBy]->(a);

MATCH (s:Song {title:"Perfect"}), (a:SongAuthor {name:"Ed Sheeran"})
CREATE (s)-[:WrittenBy]->(a);

MATCH (c:RecordingCompany {name:"Universal Music"}), (s:Song {title:"Dracula"})
CREATE (c)-[:Finances]->(s);

MATCH (c:RecordingCompany {name:"Sony Music"}), (s:Song {title:"Perfect"})
CREATE (c)-[:Finances]->(s);

MATCH (s:Song {title:"Dracula"}), (r:RecordingStudio {name:"Wave House"})
CREATE (s)-[:RecordedIn]->(r);

MATCH (s:Song {title:"Perfect"}), (r:RecordingStudio {name:"Studio B"})
CREATE (s)-[:RecordedIn]->(r);

MATCH (a:Artist {name:"Tame Impala"}), (c:RecordingCompany {name:"Universal Music"})
CREATE (a)-[:ManagedBy]->(c);
```

## Simple Queries

```cypher
// (a) List the names of songs written by "Kevin Parker"
MATCH (s:Song)-[:WrittenBy]->(:SongAuthor {name:"Kevin Parker"})
RETURN s.title;

// (b) List the names of record companies who have financed the song "Dracula"
MATCH (c:RecordingCompany)-[:Finances]->(:Song {title:"Dracula"})
RETURN c.name;

// (c) List the names of artists performing the song "Dracula"
MATCH (a:Artist)-[:Performs]->(:Song {title:"Dracula"})
RETURN a.name;

// (d) Name the songs recorded by the studio "Wave House"
MATCH (s:Song)-[:RecordedIn]->(:RecordingStudio {name:"Wave House"})
RETURN s.title;
```

---

# 3. Employee Database

## Create Nodes

```cypher
CREATE
(:Employee {name:"Joel Guedes",salary:50000}),
(:Employee {name:"Alice",salary:60000}),
(:Employee {name:"Bob",salary:55000}),

(:Department {name:"Software Development"}),
(:Department {name:"HR"}),
(:Department {name:"Finance"}),

(:Skillset {skill:"Python"}),
(:Skillset {skill:"Java"}),
(:Skillset {skill:"SQL"}),

(:Project {name:"Website"}),
(:Project {name:"Database"}),
(:Project {name:"Automation"});
```

## Create Relationships

```cypher
MATCH (e:Employee {name:"Joel Guedes"}), (d:Department {name:"Software Development"})
CREATE (e)-[:Works_in]->(d);

MATCH (e:Employee {name:"Alice"}), (d:Department {name:"Software Development"})
CREATE (e)-[:Works_in]->(d);

MATCH (e:Employee {name:"Bob"}), (d:Department {name:"HR"})
CREATE (e)-[:Works_in]->(d);

MATCH (e:Employee {name:"Joel Guedes"}), (s:Skillset {skill:"Python"})
CREATE (e)-[:Has_acquired]->(s);

MATCH (e:Employee {name:"Alice"}), (s:Skillset {skill:"Java"})
CREATE (e)-[:Has_acquired]->(s);

MATCH (e:Employee {name:"Bob"}), (s:Skillset {skill:"SQL"})
CREATE (e)-[:Has_acquired]->(s);

MATCH (e:Employee {name:"Joel Guedes"}), (p:Project {name:"Website"})
CREATE (e)-[:Assigned_to]->(p);

MATCH (e:Employee {name:"Alice"}), (p:Project {name:"Database"})
CREATE (e)-[:Assigned_to]->(p);

MATCH (p:Project {name:"Website"}), (d:Department {name:"Software Development"})
CREATE (p)-[:Controlled_by]->(d);

MATCH (e:Employee {name:"Joel Guedes"}), (p:Project {name:"Website"})
CREATE (e)-[:Project_manager]->(p);

MATCH (e:Employee {name:"Alice"}), (d:Department {name:"HR"})
CREATE (e)-[:Manages]->(d);
```

## Simple Queries

```cypher
// (a) List the names of employees in the department "Software Development"
MATCH (e:Employee)-[:Works_in]->(:Department {name:"Software Development"})
RETURN e.name;

// (b) List the projects along with their properties, controlled by department "Software Development"
MATCH (p:Project)-[:Controlled_by]->(:Department {name:"Software Development"})
RETURN p, properties(p);

// (c) List the departments along with the count of employees in it
MATCH (e:Employee)-[:Works_in]->(d:Department)
RETURN d.name, count(e);

// (d) List the skillset for an employee "Joel Guedes"
MATCH (:Employee {name:"Joel Guedes"})-[:Has_acquired]->(s:Skillset)
RETURN s.skill;
```

---

# 4. Movie Database

## Create Nodes

```cypher
CREATE
(:Actor {name:"Cillian Murphy",actorId:1}),
(:Actor {name:"Robert Downey Jr.",actorId:2}),
(:Actor {name:"Tom Hanks",actorId:3}),

(:Movie {title:"Oppenheimer",releaseYear:2023}),
(:Movie {title:"Inception",releaseYear:2010}),
(:Movie {title:"Interstellar",releaseYear:2014}),

(:Role {name:"J. Robert Oppenheimer"}),
(:Role {name:"Lewis Strauss"}),
(:Role {name:"Cooper"}),

(:Director {name:"Christopher Nolan"}),
(:Director {name:"Robert Zemeckis"}),
(:Director {name:"David Yates"}),

(:Producer {name:"Emma Thomas"}),
(:Producer {name:"Wendy Finerman"}),
(:Producer {name:"David Heyman"}),

(:Financier {name:"Studio A"}),
(:Financier {name:"Studio B"}),
(:Financier {name:"Studio C"}),

(:Reviewer {name:"Alice"}),
(:Reviewer {name:"Bob"}),
(:Reviewer {name:"Charlie"});
```

## Create Relationships

```cypher
MATCH (a:Actor {name:"Cillian Murphy"}), (m:Movie {title:"Oppenheimer"})
CREATE (a)-[:ACTED_IN]->(m);

MATCH (a:Actor {name:"Robert Downey Jr."}), (m:Movie {title:"Oppenheimer"})
CREATE (a)-[:ACTED_IN]->(m);

MATCH (a:Actor {name:"Tom Hanks"}), (m:Movie {title:"Interstellar"})
CREATE (a)-[:ACTED_IN]->(m);

MATCH (a:Actor {name:"Cillian Murphy"}), (r:Role {name:"J. Robert Oppenheimer"})
CREATE (a)-[:PLAYED]->(r);

MATCH (r:Role {name:"J. Robert Oppenheimer"}), (m:Movie {title:"Oppenheimer"})
CREATE (r)-[:ROLE_IN]->(m);

MATCH (d:Director {name:"Christopher Nolan"}), (m:Movie {title:"Oppenheimer"})
CREATE (d)-[:DIRECTED]->(m);

MATCH (p:Producer {name:"Emma Thomas"}), (m:Movie {title:"Oppenheimer"})
CREATE (p)-[:PRODUCED]->(m);

MATCH (f:Financier {name:"Studio A"}), (m:Movie {title:"Oppenheimer"})
CREATE (f)-[:FINANCED]->(m);

MATCH (r1:Reviewer {name:"Alice"}), (r2:Reviewer {name:"Bob"})
CREATE (r1)-[:FOLLOWS]->(r2);

MATCH (r1:Reviewer {name:"Alice"}), (m:Movie {title:"Oppenheimer"})
CREATE (r1)-[:REVIEWED]->(m);

MATCH (r2:Reviewer {name:"Bob"}), (m:Movie {title:"Oppenheimer"})
CREATE (r2)-[:REVIEWED]->(m);

MATCH (r:Reviewer {name:"Charlie"}), (m:Movie {title:"Inception"})
CREATE (r)-[:REVIEWED]->(m);
```

## Simple Queries

```cypher
// (a) Find all actors who have acted in a movie "Oppenheimer"
MATCH (a:Actor)-[:ACTED_IN]->(:Movie {title:"Oppenheimer"})
RETURN a.name;

// (b) Find all reviewer pairs, one following the other and both reviewing the same movie, and return entire subgraphs
MATCH p = (r1:Reviewer)-[:FOLLOWS]->(r2:Reviewer)-[:REVIEWED]->(m:Movie)<-[:REVIEWED]-(r1)
RETURN p;

// (c) Find all actors that acted in a movie together after 2010 and return the actor names and movie node
MATCH (a1:Actor)-[:ACTED_IN]->(m:Movie)<-[:ACTED_IN]-(a2:Actor)
WHERE m.releaseYear > 2010 AND a1.actorId < a2.actorId
RETURN a1.name, a2.name, m;

// (d) Find all movies produced by "Emma Thomas"
MATCH (:Producer {name:"Emma Thomas"})-[:PRODUCED]->(m:Movie)
RETURN m.title;
```

---

# 5. Social Network Database

## Create Nodes

```cypher
CREATE
(:Person {name:"John",birthYear:2000}),
(:Person {name:"Alice",birthYear:2000}),
(:Person {name:"Bob",birthYear:1999}),

(:Affiliation {name:"College"}),
(:Affiliation {name:"Company"}),
(:Affiliation {name:"Sports Club"}),

(:Group {name:"Developers"}),
(:Group {name:"Gamers"}),
(:Group {name:"Readers"}),

(:Story {title:"My First Post"}),
(:Story {title:"Travel Story"}),
(:Story {title:"Tech News"}),

(:Timeline {name:"John Timeline",year:2015}),
(:Timeline {name:"Alice Timeline",year:2016}),
(:Timeline {name:"Bob Timeline",year:2017}),

(:Message {content:"Hello",sentOn:"2015-03-10"}),
(:Message {content:"Good Morning",sentOn:"2015-06-15"}),
(:Message {content:"How are you?",sentOn:"2016-01-20"});
```

## Create Relationships

```cypher
MATCH (p1:Person {name:"John"}), (p2:Person {name:"Alice"})
CREATE (p1)-[:Friend_of {since:2010}]->(p2);

MATCH (p1:Person {name:"John"}), (p2:Person {name:"Bob"})
CREATE (p1)-[:Friend_of {since:2012}]->(p2);

MATCH (p:Person {name:"John"}), (a:Affiliation {name:"College"})
CREATE (p)-[:Affiliated_to]->(a);

MATCH (p:Person {name:"Alice"}), (a:Affiliation {name:"Company"})
CREATE (p)-[:Affiliated_to]->(a);

MATCH (p:Person {name:"John"}), (g:Group {name:"Developers"})
CREATE (p)-[:Belongs_to]->(g);

MATCH (p:Person {name:"Alice"}), (g:Group {name:"Gamers"})
CREATE (p)-[:Belongs_to]->(g);

MATCH (p:Person {name:"John"}), (s:Story {title:"My First Post"})
CREATE (p)-[:Creates]->(s);

MATCH (s:Story {title:"Travel Story"}), (p:Person {name:"Alice"})
CREATE (s)-[:Refers_to]->(p);

MATCH (m:Message {content:"Hello"}), (s:Story {title:"My First Post"})
CREATE (m)-[:Reference_for]->(s);

MATCH (p:Person {name:"John"}), (t:Timeline {name:"John Timeline"})
CREATE (p)-[:Creates]->(t);

MATCH (t:Timeline {name:"John Timeline"}), (m:Message {content:"Hello"})
CREATE (t)-[:Contains]->(m);

MATCH (t:Timeline {name:"John Timeline"}), (m:Message {content:"Good Morning"})
CREATE (t)-[:Contains]->(m);
```

## Simple Queries

```cypher
// (a) Find all friends of "John", along with the year since when John knows them
MATCH (:Person {name:"John"})-[r:Friend_of]-(f:Person)
RETURN f.name, r.since;

// (b) List out the affiliations of John
MATCH (:Person {name:"John"})-[:Affiliated_to]->(a:Affiliation)
RETURN a.name;

// (c) Find all friends of John, who are born in the same year as John
MATCH (john:Person {name:"John"})-[:Friend_of]-(f:Person)
WHERE f.birthYear = john.birthYear
RETURN f.name;

// (d) List out the messages posted by John in his timeline, during the year 2015
MATCH (:Person {name:"John"})-[:Creates]->(:Timeline {year:2015})-[:Contains]->(m:Message)
RETURN m.content, m.sentOn;
```

---

## Verification Queries

Run these queries after creating each database:

```cypher
// Display all nodes
MATCH (n) RETURN n;

// Display properties of nodes
MATCH (n) RETURN properties(n);

// Display distinct labels
MATCH (n) RETURN DISTINCT labels(n) AS labels;

// Display node IDs and labels
MATCH (n) RETURN id(n) AS id, labels(n) AS labels;

// Display relationships and their properties
MATCH (a)-[r]->(b)
RETURN type(r) AS relationship, properties(r) AS props, a, b;

// Display all relationship types
CALL db.relationshipTypes();
```