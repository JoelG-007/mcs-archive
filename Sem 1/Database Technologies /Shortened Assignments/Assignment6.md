# Assignment 6 – Neo4j Complex Queries

---

## 1. Library Database

### Create Nodes

```cypher
CREATE
(:Author {name:"J.R.R. Tolkien",city:"Pune"}),
(:Author {name:"George Orwell",city:"Mumbai"}),
(:Author {name:"Frank Herbert",city:"London"}),

(:Reader {name:"Joel Guedes"}),
(:Reader {name:"Alice"}),
(:Reader {name:"Bob"}),

(:Book {title:"The Hobbit"}),
(:Book {title:"The Lord of the Rings"}),
(:Book {title:"Dune"}),

(:Publisher {name:"Bloomsbury"}),
(:Publisher {name:"Penguin"}),
(:Publisher {name:"HarperCollins"}),

(:Reviewer {name:"David"}),
(:Reviewer {name:"Emma"}),
(:Reviewer {name:"Frank"}),

(:Translator {name:"John"}),
(:Translator {name:"Mary"}),
(:Translator {name:"Peter"}),

(:Supplier {name:"BookWorld"}),
(:Supplier {name:"ReadMore"}),
(:Supplier {name:"PageTurner"});
```

### Create Relationships

```cypher
// Authors and books
MATCH (a:Author {name:"J.R.R. Tolkien"}), (b:Book {title:"The Hobbit"})
CREATE (a)-[:WROTE]->(b);

MATCH (a:Author {name:"George Orwell"}), (b:Book {title:"The Lord of the Rings"})
CREATE (a)-[:WROTE]->(b);

MATCH (a:Author {name:"Frank Herbert"}), (b:Book {title:"Dune"})
CREATE (a)-[:WROTE]->(b);

// Publishers
MATCH (p:Publisher {name:"Bloomsbury"}), (b:Book {title:"The Hobbit"})
CREATE (b)-[:PublishedBy]->(p);

MATCH (p:Publisher {name:"Penguin"}), (b:Book {title:"The Lord of the Rings"})
CREATE (b)-[:PublishedBy]->(p);

MATCH (p:Publisher {name:"HarperCollins"}), (b:Book {title:"Dune"})
CREATE (b)-[:PublishedBy]->(p);

// Recommendations
MATCH (r:Reader {name:"Joel Guedes"}), (b:Book {title:"The Hobbit"})
CREATE (r)-[:Recommended]->(b);

MATCH (r:Reader {name:"Joel Guedes"}), (b:Book {title:"Dune"})
CREATE (r)-[:Recommended]->(b);

MATCH (r:Reader {name:"Alice"}), (b:Book {title:"The Lord of the Rings"})
CREATE (r)-[:Recommended]->(b);

// Reading
MATCH (r:Reader {name:"Alice"}), (b:Book {title:"The Hobbit"})
CREATE (r)-[:Read]->(b);

MATCH (r:Reader {name:"Alice"}), (b:Book {title:"The Lord of the Rings"})
CREATE (r)-[:Read]->(b);

MATCH (r:Reader {name:"Alice"}), (b:Book {title:"Dune"})
CREATE (r)-[:Read]->(b);

MATCH (r:Reader {name:"Bob"}), (b:Book {title:"The Hobbit"})
CREATE (r)-[:Read]->(b);

// Issuing
MATCH (r:Reader {name:"Joel Guedes"}), (b:Book {title:"The Hobbit"})
CREATE (r)-[:IssuedBy]->(b);

MATCH (r:Reader {name:"Bob"}), (b:Book {title:"Dune"})
CREATE (r)-[:IssuedBy]->(b);

// Other relationships
MATCH (s:Supplier {name:"BookWorld"}), (b:Book {title:"The Hobbit"})
CREATE (s)-[:Supplies]->(b);

MATCH (r:Reviewer {name:"David"}), (b:Book {title:"Dune"})
CREATE (r)-[:ReviewedBy]->(b);

MATCH (t:Translator {name:"John"}), (b:Book {title:"The Hobbit"})
CREATE (t)-[:TranslatedBy]->(b);
```

### Complex Queries

```cypher
// (a) List all readers who have recommended either "The Lord of the Rings", "The Hobbit" or "Dune"
MATCH (r:Reader)-[:Recommended]->(b:Book)
WHERE b.title IN ["The Lord of the Rings", "The Hobbit", "Dune"]
RETURN DISTINCT r.name AS reader
ORDER BY reader;

// (b) List the readers who haven't recommended any book
MATCH (r:Reader)
WHERE NOT (r)-[:Recommended]->(:Book)
RETURN r.name AS reader
ORDER BY reader;

// (c) List the authors who have written a book that has been read / issued by the maximum number of readers
MATCH (a:Author)-[:WROTE]->(b:Book)<-[:Read|IssuedBy]-(r:Reader)
WITH a, b, count(DISTINCT r) AS readers
WITH max(readers) AS maxReaders, collect({author:a, book:b, readers:readers}) AS rows
UNWIND rows AS row
WITH row, maxReaders
WHERE row.readers = maxReaders
RETURN row.author.name AS author, row.book.title AS book, row.readers AS readers;

// (d) List the names of books recommended by "Joel Guedes" and read by at least one reader
MATCH (:Reader {name:"Joel Guedes"})-[:Recommended]->(b:Book)<-[:Read]-(r:Reader)
RETURN b.title AS book, count(DISTINCT r) AS readers
ORDER BY book;

// (e) List the names of books recommended by "Joel Guedes" and read by the maximum number of readers
MATCH (:Reader {name:"Joel Guedes"})-[:Recommended]->(b:Book)
OPTIONAL MATCH (b)<-[:Read]-(r:Reader)
WITH b, count(DISTINCT r) AS readers
WITH max(readers) AS maxReaders, collect({book:b.title, readers:readers}) AS rows
UNWIND rows AS row
WITH row, maxReaders
WHERE row.readers = maxReaders
RETURN row.book AS book, row.readers AS readers;

// (f) List the names of publishers who haven't published any books written by authors from Pune or Mumbai
MATCH (p:Publisher)
OPTIONAL MATCH (p)<-[:PublishedBy]-(:Book)<-[:WROTE]-(a:Author)
WHERE a.city IN ["Pune", "Mumbai"]
WITH p, count(a) AS localAuthorBooks
WHERE localAuthorBooks = 0
RETURN p.name AS publisher
ORDER BY publisher;

// (g) List the names of voracious readers (3 or more books)
MATCH (r:Reader)-[:Read]->(b:Book)
WITH r, count(DISTINCT b) AS booksRead
WHERE booksRead >= 3
RETURN r.name AS reader, booksRead
ORDER BY booksRead DESC, reader;
```

---

## 2. Song Database

### Create Nodes

```cypher
CREATE
(:Artist {name:"Tame Impala"}),
(:Artist {name:"Ed Sheeran"}),
(:Artist {name:"Adele"}),

(:SongAuthor {name:"Kevin Parker"}),
(:SongAuthor {name:"Ed Sheeran"}),
(:SongAuthor {name:"Taylor Swift"}),

(:RecordingCompany {name:"Universal Music"}),
(:RecordingCompany {name:"Sony Music"}),
(:RecordingCompany {name:"Warner Music"}),

(:RecordingStudio {name:"Electric Lady Studios"}),
(:RecordingStudio {name:"Wave House"}),
(:RecordingStudio {name:"Studio B"}),

(:Song {title:"Dracula"}),
(:Song {title:"Perfect"}),
(:Song {title:"Anti-Hero"});
```

### Create Relationships

```cypher
// Artists performing songs
MATCH (a:Artist {name:"Tame Impala"}), (s:Song {title:"Dracula"})
CREATE (a)-[:Performs]->(s);

MATCH (a:Artist {name:"Tame Impala"}), (s:Song {title:"Perfect"})
CREATE (a)-[:Performs]->(s);

MATCH (a:Artist {name:"Ed Sheeran"}), (s:Song {title:"Anti-Hero"})
CREATE (a)-[:Performs]->(s);

// Song writers
MATCH (s:Song {title:"Dracula"}), (w:SongAuthor {name:"Kevin Parker"})
CREATE (s)-[:WrittenBy]->(w);

MATCH (s:Song {title:"Perfect"}), (w:SongAuthor {name:"Kevin Parker"})
CREATE (s)-[:WrittenBy]->(w);

MATCH (s:Song {title:"Anti-Hero"}), (w:SongAuthor {name:"Taylor Swift"})
CREATE (s)-[:WrittenBy]->(w);

// Recording studios
MATCH (s:Song {title:"Dracula"}), (r:RecordingStudio {name:"Electric Lady Studios"})
CREATE (s)-[:RecordedIn]->(r);

MATCH (s:Song {title:"Perfect"}), (r:RecordingStudio {name:"Electric Lady Studios"})
CREATE (s)-[:RecordedIn]->(r);

MATCH (s:Song {title:"Anti-Hero"}), (r:RecordingStudio {name:"Wave House"})
CREATE (s)-[:RecordedIn]->(r);

// Financing
MATCH (c:RecordingCompany {name:"Universal Music"}), (s:Song {title:"Dracula"})
CREATE (c)-[:Finances]->(s);

MATCH (c:RecordingCompany {name:"Universal Music"}), (s:Song {title:"Perfect"})
CREATE (c)-[:Finances]->(s);

MATCH (c:RecordingCompany {name:"Sony Music"}), (s:Song {title:"Anti-Hero"})
CREATE (c)-[:Finances]->(s);

// Artist management
MATCH (a:Artist {name:"Tame Impala"}), (c:RecordingCompany {name:"Universal Music"})
CREATE (a)-[:ManagedBy]->(c);
```

### Complex Queries

```cypher
// (a) List the names of artists who have sung only songs written by "Kevin Parker"
MATCH (a:Artist)-[:Performs]->(s:Song)-[:WrittenBy]->(w:SongAuthor)
WITH a, collect(DISTINCT w.name) AS writers
WHERE writers = ["Kevin Parker"]
RETURN a.name AS artist;

// (b) List the names of artists who have sung the maximum number of songs recorded by "Electric Lady Studios"
MATCH (a:Artist)-[:Performs]->(s:Song)-[:RecordedIn]->(:RecordingStudio {name:"Electric Lady Studios"})
WITH a, count(DISTINCT s) AS songs
WITH max(songs) AS maxSongs, collect({artist:a.name, songs:songs}) AS rows
UNWIND rows AS row
WITH row, maxSongs
WHERE row.songs = maxSongs
RETURN row.artist AS artist, row.songs AS songs
ORDER BY artist;

// (c) List the names of songs financed by "Universal Music" and sung by "Tame Impala"
MATCH (:RecordingCompany {name:"Universal Music"})-[:Finances]->(s:Song)<-[:Performs]-(:Artist {name:"Tame Impala"})
RETURN s.title AS song
ORDER BY song;
```

---

## 3. Employee Database

### Create Nodes

```cypher
CREATE
(:Employee {name:"Joel Guedes"}),
(:Employee {name:"Alice"}),
(:Employee {name:"Schnauder Roist"}),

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

### Create Relationships

```cypher
// Employee departments
MATCH (e:Employee {name:"Joel Guedes"}), (d:Department {name:"Software Development"})
CREATE (e)-[:Works_in]->(d);

MATCH (e:Employee {name:"Alice"}), (d:Department {name:"Software Development"})
CREATE (e)-[:Works_in]->(d);

MATCH (e:Employee {name:"Schnauder Roist"}), (d:Department {name:"HR"})
CREATE (e)-[:Works_in]->(d);

// Skills
MATCH (e:Employee {name:"Joel Guedes"}), (s:Skillset {skill:"Python"})
CREATE (e)-[:Has_acquired]->(s);

MATCH (e:Employee {name:"Joel Guedes"}), (s:Skillset {skill:"SQL"})
CREATE (e)-[:Has_acquired]->(s);

MATCH (e:Employee {name:"Alice"}), (s:Skillset {skill:"Python"})
CREATE (e)-[:Has_acquired]->(s);

MATCH (e:Employee {name:"Alice"}), (s:Skillset {skill:"SQL"})
CREATE (e)-[:Has_acquired]->(s);

MATCH (e:Employee {name:"Schnauder Roist"}), (s:Skillset {skill:"Java"})
CREATE (e)-[:Has_acquired]->(s);

// Project assignments
MATCH (e:Employee {name:"Joel Guedes"}), (p:Project {name:"Website"})
CREATE (e)-[:Assigned_to]->(p);

MATCH (e:Employee {name:"Alice"}), (p:Project {name:"Website"})
CREATE (e)-[:Assigned_to]->(p);

MATCH (e:Employee {name:"Schnauder Roist"}), (p:Project {name:"Database"})
CREATE (e)-[:Assigned_to]->(p);

// Department controls projects
MATCH (p:Project {name:"Website"}), (d:Department {name:"Software Development"})
CREATE (p)-[:Controlled_by]->(d);

MATCH (p:Project {name:"Database"}), (d:Department {name:"HR"})
CREATE (p)-[:Controlled_by]->(d);

// Department management
MATCH (e:Employee {name:"Schnauder Roist"}), (d:Department {name:"HR"})
CREATE (e)-[:Manages]->(d);
```

### Complex Queries

```cypher
// (a) List the names of employees having exactly the same skills as "Joel Guedes"
MATCH (e1:Employee {name:"Joel Guedes"})-[:Has_acquired]->(s:Skillset)
WITH e1, collect(s) AS skills
MATCH (e2:Employee)
WHERE e2 <> e1
OPTIONAL MATCH (e2)-[:Has_acquired]->(s2:Skillset)
WITH e1, skills, e2, collect(s2) AS skills2
WHERE size(skills) = size(skills2)
  AND all(x IN skills WHERE x IN skills2)
RETURN e2.name AS employee;

// (a) Alternative: employees who share at least one skill with Joel
MATCH (e1:Employee {name:"Joel Guedes"})-[:Has_acquired]->(s:Skillset)<-[:Has_acquired]-(e2:Employee)
WHERE e1 <> e2
RETURN e2.name AS employee, collect(s.skill) AS sharedSkills
ORDER BY employee;

// (b) List the projects controlled by the department "Software Development" and having employees of the same department working in them
MATCH (d:Department {name:"Software Development"})<-[:Controlled_by]-(p:Project)<-[:Assigned_to]-(e:Employee)-[:Works_in]->(d)
RETURN p.name AS project, collect(DISTINCT e.name) AS employees;

// (c) List the names of the projects belonging to departments managed by employee "Schnauder Roist"
MATCH (:Employee {name:"Schnauder Roist"})-[:Manages]->(d:Department)<-[:Controlled_by]-(p:Project)
RETURN p.name AS project, d.name AS department
ORDER BY project;
```

---

## 4. Movie Database

### Create Nodes

```cypher
CREATE
(:Actor {name:"Cillian Murphy",actorId:1}),
(:Actor {name:"Robert Downey Jr.",actorId:2}),
(:Actor {name:"Leonardo DiCaprio",actorId:3}),

(:Movie {title:"Oppenheimer",releaseYear:2023}),
(:Movie {title:"Inception",releaseYear:2010}),
(:Movie {title:"Interstellar",releaseYear:2014}),

(:Role {character:"Oppenheimer"}),
(:Role {character:"Strauss"}),
(:Role {character:"Cobb"}),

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

### Create Relationships

```cypher
// Actors in movies
MATCH (a:Actor {name:"Cillian Murphy"}), (m:Movie {title:"Oppenheimer"})
CREATE (a)-[:ACTED_IN]->(m);

MATCH (a:Actor {name:"Robert Downey Jr."}), (m:Movie {title:"Oppenheimer"})
CREATE (a)-[:ACTED_IN]->(m);

MATCH (a:Actor {name:"Cillian Murphy"}), (m:Movie {title:"Inception"})
CREATE (a)-[:ACTED_IN]->(m);

MATCH (a:Actor {name:"Robert Downey Jr."}), (m:Movie {title:"Inception"})
CREATE (a)-[:ACTED_IN]->(m);

MATCH (a:Actor {name:"Leonardo DiCaprio"}), (m:Movie {title:"Interstellar"})
CREATE (a)-[:ACTED_IN]->(m);

// Actor roles
MATCH (a:Actor {name:"Cillian Murphy"}), (r:Role {character:"Oppenheimer"})
CREATE (a)-[:PLAYED]->(r);

MATCH (a:Actor {name:"Robert Downey Jr."}), (r:Role {character:"Strauss"})
CREATE (a)-[:PLAYED]->(r);

MATCH (a:Actor {name:"Leonardo DiCaprio"}), (r:Role {character:"Cobb"})
CREATE (a)-[:PLAYED]->(r);

// Roles in movies
MATCH (r:Role {character:"Oppenheimer"}), (m:Movie {title:"Oppenheimer"})
CREATE (r)-[:ROLE_IN]->(m);

MATCH (r:Role {character:"Oppenheimer"}), (m:Movie {title:"Inception"})
CREATE (r)-[:ROLE_IN]->(m);

MATCH (r:Role {character:"Strauss"}), (m:Movie {title:"Oppenheimer"})
CREATE (r)-[:ROLE_IN]->(m);

MATCH (r:Role {character:"Strauss"}), (m:Movie {title:"Inception"})
CREATE (r)-[:ROLE_IN]->(m);

MATCH (r:Role {character:"Cobb"}), (m:Movie {title:"Interstellar"})
CREATE (r)-[:ROLE_IN]->(m);

// Director and producer
MATCH (d:Director {name:"Christopher Nolan"}), (m:Movie {title:"Oppenheimer"})
CREATE (d)-[:DIRECTED]->(m);

MATCH (p:Producer {name:"Emma Thomas"}), (m:Movie {title:"Oppenheimer"})
CREATE (p)-[:PRODUCED]->(m);

// Financing
MATCH (f:Financier {name:"Studio A"}), (m:Movie {title:"Oppenheimer"})
CREATE (f)-[:FINANCED]->(m);

// Reviewer relationships
MATCH (r1:Reviewer {name:"Alice"}), (r2:Reviewer {name:"Bob"})
CREATE (r1)-[:FOLLOWS]->(r2);

MATCH (r1:Reviewer {name:"Alice"}), (m:Movie {title:"Oppenheimer"})
CREATE (r1)-[:REVIEWED]->(m);

MATCH (r2:Reviewer {name:"Bob"}), (m:Movie {title:"Oppenheimer"})
CREATE (r2)-[:REVIEWED]->(m);

MATCH (r:Reviewer {name:"Charlie"}), (m:Movie {title:"Inception"})
CREATE (r)-[:REVIEWED]->(m);
```

### Complex Queries

```cypher
// (a) List the names of actors that paired in multiple movies together
MATCH (a1:Actor)-[:ACTED_IN]->(m:Movie)<-[:ACTED_IN]-(a2:Actor)
WHERE a1.actorId < a2.actorId
WITH a1, a2, collect(m.title) AS movies
WHERE size(movies) > 1
RETURN a1.name AS actor1, a2.name AS actor2, movies;

// (b) List all pairs of actors-movie subgraphs along with the roles played (graph view)
MATCH (a1:Actor)-[e1:ACTED_IN]->(m:Movie)<-[e2:ACTED_IN]-(a2:Actor)
WHERE a1.actorId < a2.actorId
MATCH (a1)-[pl1:PLAYED]->(r1:Role)-[ri1:ROLE_IN]->(m)
MATCH (a2)-[pl2:PLAYED]->(r2:Role)-[ri2:ROLE_IN]->(m)
RETURN a1, e1, m, e2, a2, pl1, r1, ri1, pl2, r2, ri2;

// (b) Same result as a table
MATCH (a1:Actor)-[:ACTED_IN]->(m:Movie)<-[:ACTED_IN]-(a2:Actor)
WHERE a1.actorId < a2.actorId
MATCH (a1)-[:PLAYED]->(r1:Role)-[:ROLE_IN]->(m)
MATCH (a2)-[:PLAYED]->(r2:Role)-[:ROLE_IN]->(m)
RETURN m.title AS movie,
       a1.name AS actor1, r1.character AS role1,
       a2.name AS actor2, r2.character AS role2
ORDER BY movie;

// (c) List all reviewers and the ones they are following, directly or via a third reviewer
MATCH (r:Reviewer)
WHERE NOT r:Person
OPTIONAL MATCH (r)-[:FOLLOWS*1..2]->(f:Reviewer)
RETURN r.name AS reviewer, collect(DISTINCT f.name) AS follows
ORDER BY reviewer;

// (d) List the names of movies that have the most number of reviews
MATCH (m:Movie)<-[:REVIEWED]-(r:Reviewer)
WITH m, count(r) AS reviews
WITH max(reviews) AS maxReviews, collect({movie:m.title, reviews:reviews}) AS rows
UNWIND rows AS row
WITH row, maxReviews
WHERE row.reviews = maxReviews
RETURN row.movie AS movie, row.reviews AS reviews;
```

---

## 5. Social Network Database

### Create Nodes

```cypher
CREATE
(:Person {name:"John",birthYear:2000}),
(:Person {name:"Tom",birthYear:1999}),
(:Person {name:"Alice",birthYear:2000}),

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
(:Timeline {name:"Tom Timeline",year:2016}),
(:Timeline {name:"Alice Timeline",year:2017}),

(:Message {content:"Hello",sentOn:"2015-03-10"}),
(:Message {content:"Good Morning",sentOn:"2015-06-15"}),
(:Message {content:"How are you?",sentOn:"2016-01-20"});
```

### Create Relationships

```cypher
// Friendships
MATCH (p1:Person {name:"John"}), (p2:Person {name:"Tom"})
CREATE (p1)-[:Friend_of]->(p2);

MATCH (p1:Person {name:"Tom"}), (p2:Person {name:"Alice"})
CREATE (p1)-[:Friend_of]->(p2);

MATCH (p1:Person {name:"John"}), (p2:Person {name:"Alice"})
CREATE (p1)-[:Friend_of]->(p2);

// Affiliations
MATCH (p:Person {name:"John"}), (a:Affiliation {name:"College"})
CREATE (p)-[:Affiliated_to]->(a);

MATCH (p:Person {name:"Tom"}), (a:Affiliation {name:"Company"})
CREATE (p)-[:Affiliated_to]->(a);

// Groups
MATCH (p:Person {name:"John"}), (g:Group {name:"Developers"})
CREATE (p)-[:Belongs_to]->(g);

MATCH (p:Person {name:"John"}), (g:Group {name:"Gamers"})
CREATE (p)-[:Belongs_to]->(g);

MATCH (p:Person {name:"John"}), (g:Group {name:"Readers"})
CREATE (p)-[:Belongs_to]->(g);

MATCH (p:Person {name:"Tom"}), (g:Group {name:"Developers"})
CREATE (p)-[:Belongs_to]->(g);

// Stories
MATCH (p:Person {name:"John"}), (s:Story {title:"My First Post"})
CREATE (p)-[:Creates]->(s);

MATCH (p:Person {name:"Tom"}), (s:Story {title:"Travel Story"})
CREATE (p)-[:Creates]->(s);

// Timelines
MATCH (p:Person {name:"John"}), (t:Timeline {name:"John Timeline"})
CREATE (p)-[:Creates]->(t);

MATCH (p:Person {name:"Tom"}), (t:Timeline {name:"Tom Timeline"})
CREATE (p)-[:Creates]->(t);

// Timeline messages
MATCH (t:Timeline {name:"John Timeline"}), (m:Message {content:"Hello"})
CREATE (t)-[:Contains]->(m);

MATCH (t:Timeline {name:"John Timeline"}), (m:Message {content:"Good Morning"})
CREATE (t)-[:Contains]->(m);

MATCH (t:Timeline {name:"Tom Timeline"}), (m:Message {content:"How are you?"})
CREATE (t)-[:Contains]->(m);

// Story references
MATCH (m:Message {content:"Hello"}), (s:Story {title:"My First Post"})
CREATE (m)-[:Reference_for]->(s);

MATCH (s:Story {title:"Travel Story"}), (p:Person {name:"Alice"})
CREATE (s)-[:Refers_to]->(p);
```

### Complex Queries

```cypher
// (a) List out the people who have created the maximum timeline messages
MATCH (p:Person)-[:Creates]->(:Timeline)-[:Contains]->(m:Message)
WITH p, count(m) AS messages
WITH max(messages) AS maxMessages, collect({person:p.name, messages:messages}) AS rows
UNWIND rows AS row
WITH row, maxMessages
WHERE row.messages = maxMessages
RETURN row.person AS person, row.messages AS messages;

// (b) List all friends of John's friend, Tom
MATCH (:Person {name:"John"})-[:Friend_of]-(tom:Person {name:"Tom"})-[:Friend_of]-(f:Person)
RETURN f.name AS friendOfTom
ORDER BY friendOfTom;

// (b) Variant that leaves John out of Tom's friends
MATCH (john:Person {name:"John"})-[:Friend_of]-(tom:Person {name:"Tom"})-[:Friend_of]-(f:Person)
WHERE f <> john
RETURN f.name AS friendOfTom
ORDER BY friendOfTom;

// (c) List the people with the maximum friends
MATCH (p:Person)-[:Friend_of]-(f:Person)
WITH p, count(DISTINCT f) AS friends
WITH max(friends) AS maxFriends, collect({person:p.name, friends:friends}) AS rows
UNWIND rows AS row
WITH row, maxFriends
WHERE row.friends = maxFriends
RETURN row.person AS person, row.friends AS friends;

// (d) List the people who are part of more than 3 groups
MATCH (p:Person)-[:Belongs_to]->(g:Group)
WITH p, count(DISTINCT g) AS groupCount
WHERE groupCount > 3
RETURN p.name AS person, groupCount;
```

---

## Important Notes

1. **Library – voracious readers:** Alice reads all 3 books, so she meets the threshold of 3.
2. **Library – publishers:** HarperCollins is linked to a book written by an author from London, so it is returned by query (f).
3. **Song – Kevin Parker:** Tame Impala performs songs written by Kevin Parker. The other artists do not meet the condition.
4. **Employee – matching skills:** Alice has exactly the same skills as Joel Guedes: Python and SQL.
5. **Movie – paired actors:** Cillian Murphy and Robert Downey Jr. appear together in Oppenheimer and Inception.
6. **Social Network – group count:** John belongs to all 3 available groups. Query (d) asks for more than 3, so it returns no records. To demonstrate a positive result, add a fourth Group node and connect John to it.
7. The Movie query `WHERE NOT r:Person` excludes reviewers that also carry the `Person` label. In this dataset, the Reviewer nodes are not labelled `Person`, so all three reviewers are included.

