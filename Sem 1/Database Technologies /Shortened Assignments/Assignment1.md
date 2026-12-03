# Assignment 1 – MongoDB: Movie Database

## 1. Create Database and Collections

```javascript
use Movie

db.createCollection("Film")
db.createCollection("Actor")

show collections
```

## 2. Insert Documents into Film Collection

```javascript
db.Film.insertMany([
    {
        filmId: 1,
        title: "Inception",
        year: 2010,
        genre: ["Sci-Fi", "Thriller"],
        actors: [
            { firstName: "Leonardo", lastName: "DiCaprio" },
            { firstName: "Tom", lastName: "Hardy" }
        ],
        directors: [
            { firstName: "Christopher", lastName: "Nolan" }
        ],
        releaseDetails: [
            {
                place: "Los Angeles",
                date: ISODate("2010-07-16"),
                rating: 8.8
            }
        ]
    },
    {
        filmId: 2,
        title: "Tenet",
        year: 2020,
        genre: ["Sci-Fi", "Action"],
        actors: [
            { firstName: "John", lastName: "Washington" },
            { firstName: "Robert", lastName: "Pattinson" }
        ],
        directors: [
            { firstName: "Christopher", lastName: "Nolan" }
        ],
        releaseDetails: [
            {
                place: "London",
                date: ISODate("2020-08-26"),
                rating: 7.3
            }
        ]
    },
    {
        filmId: 3,
        title: "Devdas",
        year: 2002,
        genre: ["Romance", "Drama"],
        actors: [
            { firstName: "Shah Rukh", lastName: "Khan" },
            { firstName: "Madhuri", lastName: "Dixit" }
        ],
        directors: [
            { firstName: "Sanjay Leela", lastName: "Bhansali" }
        ],
        releaseDetails: [
            {
                place: "Mumbai",
                date: ISODate("2002-07-12"),
                rating: 7.5
            }
        ]
    }
])
```

## 3. Insert Documents into Actor Collection

```javascript
db.Actor.insertMany([
    {
        actorId: 1,
        firstName: "Leonardo",
        lastName: "DiCaprio",
        address: {
            street: "Hollywood Boulevard",
            city: "Los Angeles",
            state: "California",
            country: "USA",
            pinCode: "90028"
        },
        contactDetails: {
            emailId: "leonardo@gmail.com",
            phoneNo: "9876543210"
        },
        age: 51
    },
    {
        actorId: 2,
        firstName: "Shah Rukh",
        lastName: "Khan",
        address: {
            street: "Mannat Road",
            city: "Mumbai",
            state: "Maharashtra",
            country: "India",
            pinCode: "400050"
        },
        contactDetails: {
            emailId: "srk@gmail.com",
            phoneNo: "9876543211"
        },
        age: 60
    },
    {
        actorId: 3,
        firstName: "Madhuri",
        lastName: "Dixit",
        address: {
            street: "Juhu Road",
            city: "Mumbai",
            state: "Maharashtra",
            country: "India",
            pinCode: "400049"
        },
        contactDetails: {
            emailId: "madhuri@gmail.com",
            phoneNo: "9876543212"
        },
        age: 59
    }
])
```

## 4. Display All Documents

**Film Collection**
```javascript
db.Film.find().pretty()
```

**Actor Collection**
```javascript
db.Actor.find().pretty()
```

## 5. Update Rating of a Film Whose Title Starts with T

```javascript
db.Film.updateOne(
    { title: /^T/ },
    {
        $set: { "releaseDetails.0.rating": 8.0 }
    }
)
```

## 6. Add a New Actor and Film

**Insert Actor**
```javascript
db.Actor.insertOne({
    actorId: 4,
    firstName: "Cillian",
    lastName: "Murphy",
    address: {
        street: "Main Street",
        city: "Cork",
        state: "Munster",
        country: "Ireland",
        pinCode: "T12"
    },
    contactDetails: {
        emailId: "cillian@gmail.com",
        phoneNo: "9876543220"
    },
    age: 50
})
```

**Insert Film**
```javascript
db.Film.insertOne({
    filmId: 4,
    title: "Oppenheimer",
    year: 2023,
    genre: ["Biography", "Drama"],
    actors: [
        { firstName: "Cillian", lastName: "Murphy" },
        { firstName: "Emily", lastName: "Blunt" }
    ],
    directors: [
        { firstName: "Christopher", lastName: "Nolan" }
    ],
    releaseDetails: [
        {
            place: "New York",
            date: ISODate("2023-07-21"),
            rating: 8.6
        }
    ]
})
```

## 7. Delete a Film

```javascript
db.Film.deleteOne({ title: "Oppenheimer" })

// Verify
db.Film.find({ title: "Oppenheimer" })
```

## 8. Delete an Actor

```javascript
db.Actor.deleteOne({
    firstName: "Cillian",
    lastName: "Murphy"
})
```

## 9. Delete All Actors Older Than a Particular Age

```javascript
db.Actor.deleteMany({
    age: { $gt: 55 }
})
```

## 10. Update Actor Address Using Actor ID

```javascript
db.Actor.updateOne(
    { actorId: 1 },
    {
        $set: {
            "address.street": "Sunset Boulevard",
            "address.city": "Los Angeles",
            "address.state": "California",
            "address.country": "USA",
            "address.pinCode": "90069"
        }
    }
)

// Check
db.Actor.findOne({ actorId: 1 })
```

## 11. Update Genre of a Film Directed by a Particular Director

```javascript
db.Film.updateOne(
    {
        directors: {
            $elemMatch: {
                firstName: "Christopher",
                lastName: "Nolan"
            }
        }
    },
    {
        $addToSet: {
            genre: "Mystery"
        }
    }
)
```