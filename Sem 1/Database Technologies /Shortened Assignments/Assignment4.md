# Assignment 4 – Neo4j 

---

## 1. Library Database

### Create Nodes

```cypher
CREATE
(:Author {name: "J.K. Rowling"}),
(:Author {name: "George Orwell"}),
(:Author {name: "J.R.R. Tolkien"}),

(:Reader {name: "Alice"}),
(:Reader {name: "Bob"}),
(:Reader {name: "Charlie"}),

(:Reviewer {name: "David"}),
(:Reviewer {name: "Emma"}),
(:Reviewer {name: "Frank"}),

(:Translator {name: "John"}),
(:Translator {name: "Mary"}),
(:Translator {name: "Peter"}),

(:Supplier {name: "BookWorld"}),
(:Supplier {name: "ReadMore"}),
(:Supplier {name: "PageTurner"}),

(:Publisher {name: "Bloomsbury"}),
(:Publisher {name: "Penguin"}),
(:Publisher {name: "HarperCollins"}),

(:Book {title: "Harry Potter"}),
(:Book {title: "1984"}),
(:Book {title: "The Hobbit"});
```

### Create Relationships

```cypher
MATCH (a:Author {name: "J.K. Rowling"}), (b:Book {title: "Harry Potter"})
CREATE (a)-[:WROTE]->(b);

MATCH (a:Author {name: "George Orwell"}), (b:Book {title: "1984"})
CREATE (a)-[:WROTE]->(b);

MATCH (b:Book {title: "Harry Potter"}), (p:Publisher {name: "Bloomsbury"})
CREATE (b)-[:PublishedBy]->(p);

MATCH (s:Supplier {name: "BookWorld"}), (b:Book {title: "1984"})
CREATE (s)-[:Supplies]->(b);

MATCH (r:Reader {name: "Alice"}), (b:Book {title: "Harry Potter"})
CREATE (r)-[:IssuedBy]->(b);

MATCH (r:Reader {name: "Bob"}), (b:Book {title: "1984"})
CREATE (r)-[:ReturnedBy]->(b);

MATCH (r:Reviewer {name: "David"}), (b:Book {title: "The Hobbit"})
CREATE (r)-[:ReviewedBy]->(b);

MATCH (t:Translator {name: "John"}), (b:Book {title: "Harry Potter"})
CREATE (t)-[:TranslatedBy]->(b);

MATCH (r:Reader {name: "Alice"}), (b:Book {title: "1984"})
CREATE (r)-[:Votes]->(b);

MATCH (r:Reader {name: "Charlie"}), (b:Book {title: "The Hobbit"})
CREATE (r)-[:Read]->(b);

MATCH (r:Reader {name: "Bob"}), (b:Book {title: "Harry Potter"})
CREATE (r)-[:Recommended]->(b);
```

### Verification

```cypher
MATCH (n) RETURN n;
MATCH (b:Book) RETURN properties(b);
MATCH (n) RETURN DISTINCT labels(n) AS labels;
MATCH (n) RETURN id(n) AS id, labels(n) AS labels;
MATCH (a)-[r]->(b) RETURN type(r) AS relationship, properties(r) AS props, a, b;
CALL db.relationshipTypes();
```

---

## 2. Song Database

### Create Nodes

```cypher
CREATE
(:Artist {name: "Taylor Swift"}),
(:Artist {name: "Ed Sheeran"}),
(:Artist {name: "Adele"}),

(:SongAuthor {name: "Taylor Swift"}),
(:SongAuthor {name: "Ed Sheeran"}),
(:SongAuthor {name: "Max Martin"}),

(:RecordingCompany {name: "Universal Music"}),
(:RecordingCompany {name: "Sony Music"}),
(:RecordingCompany {name: "Warner Music"}),

(:RecordingStudio {name: "Studio A"}),
(:RecordingStudio {name: "Studio B"}),
(:RecordingStudio {name: "Studio C"}),

(:Song {title: "Anti-Hero"}),
(:Song {title: "Perfect"}),
(:Song {title: "Hello"});
```

### Create Relationships

```cypher
MATCH (a:Artist {name: "Taylor Swift"}), (s:Song {title: "Anti-Hero"})
CREATE (a)-[:Performs]->(s);

MATCH (a:Artist {name: "Ed Sheeran"}), (s:Song {title: "Perfect"})
CREATE (a)-[:Performs]->(s);

MATCH (s:Song {title: "Anti-Hero"}), (a:SongAuthor {name: "Taylor Swift"})
CREATE (s)-[:WrittenBy]->(a);

MATCH (s:Song {title: "Perfect"}), (a:SongAuthor {name: "Ed Sheeran"})
CREATE (s)-[:WrittenBy]->(a);

MATCH (s:Song {title: "Hello"}), (r:RecordingStudio {name: "Studio A"})
CREATE (s)-[:RecordedIn]->(r);

MATCH (a:Artist {name: "Taylor Swift"}), (c:RecordingCompany {name: "Universal Music"})
CREATE (a)-[:ManagedBy]->(c);

MATCH (c:RecordingCompany {name: "Sony Music"}), (s:Song {title: "Perfect"})
CREATE (c)-[:Finances]->(s);
```

### Verification

```cypher
MATCH (n) RETURN n;
MATCH (b:Song) RETURN properties(b);
MATCH (n) RETURN DISTINCT labels(n) AS labels;
MATCH (n) RETURN id(n) AS id, labels(n) AS labels;
MATCH (a)-[r]->(b) RETURN type(r) AS relationship, properties(r) AS props, a, b;
CALL db.relationshipTypes();
```

---

## 3. Employee Database

### Create Nodes

```cypher
CREATE
(:Employee {name: "Alice", salary: 50000}),
(:Employee {name: "Bob", salary: 60000}),
(:Employee {name: "Charlie", salary: 55000}),

(:Department {name: "IT"}),
(:Department {name: "HR"}),
(:Department {name: "Finance"}),

(:Skillset {name: "Python"}),
(:Skillset {name: "Java"}),
(:Skillset {name: "SQL"}),

(:Project {name: "Website"}),
(:Project {name: "Database"}),
(:Project {name: "Automation"});
```

### Create Relationships

```cypher
MATCH (e:Employee {name: "Alice"}), (d:Department {name: "IT"})
CREATE (e)-[:Works_in]->(d);

MATCH (e:Employee {name: "Bob"}), (d:Department {name: "HR"})
CREATE (e)-[:Works_in]->(d);

MATCH (e:Employee {name: "Alice"}), (s:Skillset {name: "Python"})
CREATE (e)-[:Has_acquired]->(s);

MATCH (e:Employee {name: "Bob"}), (s:Skillset {name: "Java"})
CREATE (e)-[:Has_acquired]->(s);

MATCH (e:Employee {name: "Alice"}), (p:Project {name: "Website"})
CREATE (e)-[:Assigned_to]->(p);

MATCH (e:Employee {name: "Charlie"}), (p:Project {name: "Database"})
CREATE (e)-[:Assigned_to]->(p);

MATCH (p:Project {name: "Website"}), (d:Department {name: "IT"})
CREATE (p)-[:Controlled_by]->(d);

MATCH (e:Employee {name: "Alice"}), (p:Project {name: "Website"})
CREATE (e)-[:Project_manager]->(p);

MATCH (e:Employee {name: "Bob"}), (d:Department {name: "HR"})
CREATE (e)-[:Manages]->(d);
```

### Verification

```cypher
MATCH (n) RETURN n;
MATCH (n:Employee) RETURN properties(n);
MATCH (n) RETURN DISTINCT labels(n) AS labels;
MATCH (n) RETURN id(n) AS id, labels(n) AS labels;
MATCH (a)-[r]->(b) RETURN type(r) AS relationship, properties(r) AS props, a, b;
CALL db.relationshipTypes();
```

---

## 4. Movie Database

### Create Nodes

```cypher
CREATE
(:Actor {name: "Leonardo DiCaprio"}),
(:Actor {name: "Tom Hanks"}),
(:Actor {name: "Emma Watson"}),

(:Movie {title: "Inception"}),
(:Movie {title: "Forrest Gump"}),
(:Movie {title: "Harry Potter"}),

(:Role {name: "Cobb"}),
(:Role {name: "Forrest"}),
(:Role {name: "Hermione"}),

(:Director {name: "Christopher Nolan"}),
(:Director {name: "Robert Zemeckis"}),
(:Director {name: "David Yates"}),

(:Producer {name: "Emma Thomas"}),
(:Producer {name: "Wendy Finerman"}),
(:Producer {name: "David Heyman"}),

(:Financier {name: "Studio A"}),
(:Financier {name: "Studio B"}),
(:Financier {name: "Studio C"}),

(:Reviewer {name: "Alice"}),
(:Reviewer {name: "Bob"}),
(:Reviewer {name: "Charlie"});
```

### Create Relationships

```cypher
MATCH (a:Actor {name: "Leonardo DiCaprio"}), (m:Movie {title: "Inception"})
CREATE (a)-[:ACTED_IN]->(m);

MATCH (a:Actor {name: "Tom Hanks"}), (m:Movie {title: "Forrest Gump"})
CREATE (a)-[:ACTED_IN]->(m);

MATCH (a:Actor {name: "Leonardo DiCaprio"}), (r:Role {name: "Cobb"})
CREATE (a)-[:PLAYED]->(r);

MATCH (r:Role {name: "Cobb"}), (m:Movie {title: "Inception"})
CREATE (r)-[:ROLE_IN]->(m);

MATCH (d:Director {name: "Christopher Nolan"}), (m:Movie {title: "Inception"})
CREATE (d)-[:DIRECTED]->(m);

MATCH (p:Producer {name: "Emma Thomas"}), (m:Movie {title: "Inception"})
CREATE (p)-[:PRODUCED]->(m);

MATCH (f:Financier {name: "Studio A"}), (m:Movie {title: "Inception"})
CREATE (f)-[:FINANCED]->(m);

MATCH (a:Actor {name: "Tom Hanks"}), (b:Actor {name: "Emma Watson"})
CREATE (a)-[:FOLLOWS]->(b);

MATCH (r:Reviewer {name: "Alice"}), (m:Movie {title: "Inception"})
CREATE (r)-[:REVIEWED]->(m);
```

### Verification

```cypher
MATCH (n) RETURN n;
MATCH (m:Movie) RETURN properties(m);
MATCH (n) RETURN DISTINCT labels(n) AS labels;
MATCH (n) RETURN id(n) AS id, labels(n) AS labels;
MATCH (a)-[r]->(b) RETURN type(r) AS relationship, properties(r) AS props, a, b;
CALL db.relationshipTypes();
```

---

## 5. Social Network Database

### Create Nodes

```cypher
CREATE
(:Person {name: "Alice"}),
(:Person {name: "Bob"}),
(:Person {name: "Charlie"}),

(:Affiliation {name: "College"}),
(:Affiliation {name: "Company"}),
(:Affiliation {name: "Club"}),

(:Group {name: "Developers"}),
(:Group {name: "Gamers"}),
(:Group {name: "Readers"}),

(:Story {title: "My First Post"}),
(:Story {title: "Travel Story"}),
(:Story {title: "Tech News"}),

(:Timeline {name: "Alice Timeline"}),
(:Timeline {name: "Bob Timeline"}),
(:Timeline {name: "Charlie Timeline"}),

(:Message {content: "Hello"}),
(:Message {content: "Good Morning"}),
(:Message {content: "How are you?"});
```

### Create Relationships

```cypher
MATCH (a:Person {name: "Alice"}), (b:Person {name: "Bob"})
CREATE (a)-[:Friend_of]->(b);

MATCH (a:Person {name: "Bob"}), (b:Person {name: "Charlie"})
CREATE (a)-[:Friend_of]->(b);

MATCH (p:Person {name: "Alice"}), (a:Affiliation {name: "College"})
CREATE (p)-[:Affiliated_to]->(a);

MATCH (p:Person {name: "Bob"}), (g:Group {name: "Developers"})
CREATE (p)-[:Belongs_to]->(g);

MATCH (p:Person {name: "Alice"}), (s:Story {title: "My First Post"})
CREATE (p)-[:Creates]->(s);

MATCH (s:Story {title: "Travel Story"}), (p:Person {name: "Bob"})
CREATE (s)-[:Refers_to]->(p);

MATCH (m:Message {content: "Hello"}), (s:Story {title: "My First Post"})
CREATE (m)-[:Reference_for]->(s);

MATCH (t:Timeline {name: "Alice Timeline"}), (m:Message {content: "Hello"})
CREATE (t)-[:Contains]->(m);
```

### Verification

```cypher
MATCH (n) RETURN n;
MATCH (n:Person) RETURN properties(n);
MATCH (n) RETURN DISTINCT labels(n) AS labels;
MATCH (n) RETURN id(n) AS id, labels(n) AS labels;
MATCH (a)-[r]->(b) RETURN type(r) AS relationship, properties(r) AS props, a, b;
CALL db.relationshipTypes();
```

---

**Note:** Neo4j's internal `id(n)` values are generated by the database and may differ each time the data is recreated. The examples use simple properties to make the graph easier to understand and verify.