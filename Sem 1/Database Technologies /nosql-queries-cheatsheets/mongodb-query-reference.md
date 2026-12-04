# MongoDB Query Reference Guide

Copy a template, replace everything inside `<angle brackets>` with your own data, and run it.
Each template is followed by an **Example** taken from your assignments (Movie and Company databases), and the last section shows how to **mix and match** several functions in one query.

**Placeholder key**

| Placeholder | Meaning |
|---|---|
| `<db>` | database name |
| `<collection>` | collection name |
| `<field>` | a field name (use `"parent.child"` for embedded fields) |
| `<value>` | a value (string in quotes, number without) |
| `<n>` | a number |
| `<date>` | date as `"YYYY-MM-DD"` |
| `<array>` | an array index, e.g. `0` |

---

## Table of Contents

1. [Database and Collections](#1-database-and-collections)
2. [Insert](#2-insert)
3. [Find (Read)](#3-find-read)
4. [Query Operators](#4-query-operators)
5. [Projection](#5-projection)
6. [Sort, Limit, Count](#6-sort-limit-count)
7. [Cursors](#7-cursors)
8. [Update](#8-update)
9. [Update Operators](#9-update-operators)
10. [Delete](#10-delete)
11. [Aggregation](#11-aggregation)
12. [Aggregation Stages](#12-aggregation-stages)
13. [MapReduce](#13-mapreduce)
14. [Dates](#14-dates)
15. [Mix and Match: Combining Functions](#15-mix-and-match-combining-functions)
16. [Quick Cheat Sheet](#16-quick-cheat-sheet)

---

## 1. Database and Collections

**Create / switch database**
```javascript
use <db>
```
Example:
```javascript
use Company
```

**Create collection**
```javascript
db.createCollection("<collection>")
```
Example:
```javascript
db.createCollection("Employee")
db.createCollection("Transaction")
```

**Show collections**
```javascript
show collections
```

[Back to top](#mongodb-query-reference-guide)

---

## 2. Insert

**Insert one document**
```javascript
db.<collection>.insertOne({
    <field>: <value>,
    <field>: <value>
})
```
Example (embedded document `address` and `contactDetails`):
```javascript
db.Actor.insertOne({
    actorId: 4,
    firstName: "Cillian",
    lastName: "Murphy",
    address: {
        street: "Main Street",
        city: "Cork",
        country: "Ireland"
    },
    contactDetails: {
        emailId: "cillian@gmail.com",
        phoneNo: "9876543220"
    },
    age: 50
})
```

**Insert many documents**
```javascript
db.<collection>.insertMany([
    { <field>: <value>, <field>: <value> },
    { <field>: <value>, <field>: <value> }
])
```
Example (dates with `ISODate`, nested `payment`):
```javascript
db.Transaction.insertMany([
    {
        transactionId: 201,
        transactionDate: ISODate("2024-01-10"),
        name: "Joel",
        transactionDetails: { itemId: 1, itemName: "Laptop", quantity: 1, price: 55000 },
        payment: { type: "Debit", totalAmount: 55000, paymentSuccessful: true },
        remark: ""
    },
    {
        transactionId: 202,
        transactionDate: ISODate("2024-01-11"),
        name: "Emily",
        transactionDetails: { itemId: 2, itemName: "Keyboard", quantity: 2, price: 1500 },
        payment: { type: "Credit", totalAmount: 3000, paymentSuccessful: true },
        remark: ""
    }
])
```

**Embedded document (nested object)**
```javascript
{
    <field>: {
        <field>: <value>,
        <field>: <value>
    }
}
```
Example:
```javascript
{ address: { houseNo: "1", street: "Farm Road", city: "Pelican Town" } }
```

**Array field**
```javascript
{ <field>: [<value>, <value>] }
```
Example:
```javascript
{ genre: ["Sci-Fi", "Thriller"] }
```

**Array of embedded documents**
```javascript
{
    <field>: [
        { <field>: <value>, <field>: <value> },
        { <field>: <value>, <field>: <value> }
    ]
}
```
Example:
```javascript
{
    actors: [
        { firstName: "Leonardo", lastName: "DiCaprio" },
        { firstName: "Tom", lastName: "Hardy" }
    ]
}
```

[Back to top](#mongodb-query-reference-guide)

---

## 3. Find (Read)

**All documents**
```javascript
db.<collection>.find()
```
Example:
```javascript
db.Employee.find()
```

**All documents, formatted**
```javascript
db.<collection>.find().pretty()
```
Example:
```javascript
db.Transaction.find().pretty()
```

**Filter by one field**
```javascript
db.<collection>.find({ <field>: <value> })
```
Example:
```javascript
db.Employee.find({ designation: "Developer" })
```

**Filter by multiple fields (AND)**
```javascript
db.<collection>.find({ <field>: <value>, <field>: <value> })
```
Example:
```javascript
db.Employee.find({ designation: "Supervisor", experience: 6 })
```

**Filter on embedded field**
```javascript
db.<collection>.find({ "<parent>.<child>": <value> })
```
Example:
```javascript
db.Transaction.find({ "payment.type": "Credit" })
```

**First matching document**
```javascript
db.<collection>.findOne({ <field>: <value> })
```
Example:
```javascript
db.Actor.findOne({ actorId: 1 })
```

[Back to top](#mongodb-query-reference-guide)

---

## 4. Query Operators

**OR**
```javascript
db.<collection>.find({
    $or: [
        { <field>: <value> },
        { <field>: <value> }
    ]
})
```
Example (Assignment 3, Q1):
```javascript
db.Employee.find({
    $or: [
        { designation: "Supervisor" },
        { designation: "Floor Manager" }
    ]
})
```

**AND (explicit)**
```javascript
db.<collection>.find({
    $and: [
        { <field>: <value> },
        { <field>: <value> }
    ]
})
```
Example:
```javascript
db.Transaction.find({
    $and: [
        { "payment.type": "Credit" },
        { "payment.totalAmount": { $gt: 1000 } }
    ]
})
```

**Comparison**
```javascript
db.<collection>.find({ <field>: { $gt:  <value> } })    // greater than
db.<collection>.find({ <field>: { $gte: <value> } })    // greater than or equal
db.<collection>.find({ <field>: { $lt:  <value> } })    // less than
db.<collection>.find({ <field>: { $lte: <value> } })    // less than or equal
db.<collection>.find({ <field>: { $ne:  <value> } })    // not equal
```
Example:
```javascript
db.Employee.find({ salary: { $gte: 2000 } })
db.Actor.find({ age: { $gt: 55 } })
```

**Range**
```javascript
db.<collection>.find({ <field>: { $gte: <value>, $lte: <value> } })
```
Example:
```javascript
db.Employee.find({ salary: { $gte: 45000, $lte: 50000 } })
```

**In a list / not in a list**
```javascript
db.<collection>.find({ <field>: { $in:  [<value>, <value>] } })
db.<collection>.find({ <field>: { $nin: [<value>, <value>] } })
```
Example:
```javascript
db.Employee.find({ designation: { $in: ["Supervisor", "Floor Manager"] } })
```

**Starts with**
```javascript
db.<collection>.find({ <field>: /^<text>/ })
```
Example:
```javascript
db.Film.find({ title: /^T/ })
```

**Ends with**
```javascript
db.<collection>.find({ <field>: /<text>$/ })
```
Example (Assignment 3, Q2):
```javascript
db.Employee.find({ firstName: /a$/ })
```

**Contains**
```javascript
db.<collection>.find({ <field>: /<text>/ })
```
Example:
```javascript
db.Film.find({ title: /ten/ })
```

**Case-insensitive match**
```javascript
db.<collection>.find({ <field>: /<text>/i })
```
Example:
```javascript
db.Film.find({ title: /inception/i })
```

**Array contains a value**
```javascript
db.<collection>.find({ <array_field>: <value> })
```
Example:
```javascript
db.Film.find({ genre: "Sci-Fi" })
```

**Array of embedded documents: match on one element**
```javascript
db.<collection>.find({
    <array_field>: {
        $elemMatch: {
            <field>: <value>,
            <field>: <value>
        }
    }
})
```
Example (Assignment 1, Q11 filter):
```javascript
db.Film.find({
    directors: {
        $elemMatch: { firstName: "Christopher", lastName: "Nolan" }
    }
})
```

**Field exists**
```javascript
db.<collection>.find({ <field>: { $exists: true } })
```
Example:
```javascript
db.Transaction.find({ remark: { $exists: true } })
```

[Back to top](#mongodb-query-reference-guide)

---

## 5. Projection

**Show only chosen fields**
```javascript
db.<collection>.find({ <filter> }, { <field>: 1, <field>: 1 })
```
Example:
```javascript
db.Employee.find({}, { firstName: 1, designation: 1 })
```

**Hide chosen fields**
```javascript
db.<collection>.find({ <filter> }, { <field>: 0 })
```
Example:
```javascript
db.Employee.find({}, { address: 0, birthDate: 0 })
```

**Hide `_id`**
```javascript
db.<collection>.find({ <filter> }, { _id: 0 })
```
Example (Assignment 3, Q1 style):
```javascript
db.Employee.find({ designation: "Supervisor" }, { _id: 0 })
```

**Specific fields only, no `_id`**
```javascript
db.<collection>.find({}, { _id: 0, <field>: 1 })
```
Example:
```javascript
db.Transaction.find({}, { _id: 0, transactionId: 1 })
```

[Back to top](#mongodb-query-reference-guide)

---

## 6. Sort, Limit, Count

**Sort ascending (1) / descending (-1)**
```javascript
db.<collection>.find().sort({ <field>: 1 })
db.<collection>.find().sort({ <field>: -1 })
```
Example (Assignment 3, Q4):
```javascript
db.Employee.find({}, { _id: 0 }).sort({ designation: -1 })
```

**Limit**
```javascript
db.<collection>.find().limit(<n>)
```
Example:
```javascript
db.Employee.find().limit(2)
```

**Skip**
```javascript
db.<collection>.find().skip(<n>)
```
Example:
```javascript
db.Employee.find().skip(1)
```

**Latest / highest document**
```javascript
db.<collection>.find({}, { _id: 0, <field>: 1 }).sort({ <date_or_number_field>: -1 }).limit(1)
```
Example (Assignment 3, Q8):
```javascript
db.Transaction.find({}, { _id: 0, transactionId: 1 }).sort({ transactionDate: -1 }).limit(1)
```

**Count all**
```javascript
db.<collection>.countDocuments()
```
Example (Assignment 3, Q5):
```javascript
db.Employee.countDocuments()
```

**Count with filter**
```javascript
db.<collection>.countDocuments({ <field>: <value> })
```
Example:
```javascript
db.Employee.countDocuments({ salary: { $gt: 46000 } })
```

**Distinct values**
```javascript
db.<collection>.distinct("<field>")
```
Example:
```javascript
db.Transaction.distinct("payment.type")
```

[Back to top](#mongodb-query-reference-guide)

---

## 7. Cursors

**Store a cursor and print each document**
```javascript
var cursor = db.<collection>.find({ <filter> })

cursor.forEach(printjson)
```
Example (Assignment 3, Q3):
```javascript
var cursor = db.Employee.find({ salary: { $gte: 2000 } })

cursor.forEach(printjson)
```

**Print as JSON string**
```javascript
db.<collection>.find({ <filter> }).forEach(doc => print(JSON.stringify(doc, null, 2)))
```
Example (Assignment 3, Q2):
```javascript
db.Employee.find({ firstName: /a$/ }).forEach(doc => print(JSON.stringify(doc, null, 2)))
```

**Cursor with projection and sort**
```javascript
var cursor = db.<collection>.find({ <filter> }, { _id: 0 }).sort({ <field>: -1 })

cursor.forEach(printjson)
```
Example (Assignment 3, Q4):
```javascript
var cursor = db.Employee.find({}, { _id: 0 }).sort({ designation: -1 })

cursor.forEach(printjson)
```

[Back to top](#mongodb-query-reference-guide)

---

## 8. Update

**Update one document**
```javascript
db.<collection>.updateOne(
    { <filter_field>: <value> },
    { $set: { <field>: <value> } }
)
```
Example (Assignment 2, Q9):
```javascript
db.Transaction.updateOne(
    { transactionId: 201 },
    { $set: { remark: "Payment Verified" } }
)
```

**Update many documents**
```javascript
db.<collection>.updateMany(
    { <filter_field>: <value> },
    { $set: { <field>: <value> } }
)
```
Example:
```javascript
db.Employee.updateMany(
    { designation: "Supervisor" },
    { $set: { designation: "Manager" } }
)
```

**Update all documents**
```javascript
db.<collection>.updateMany(
    {},
    { $inc: { <field>: <n> } }
)
```
Example (Assignment 2, Q5):
```javascript
db.Employee.updateMany(
    {},
    { $inc: { salary: 4000 } }
)
```

**Update using two filter conditions**
```javascript
db.<collection>.updateOne(
    { <field>: <value>, <field>: <value> },
    { $set: { <field>: <value> } }
)
```
Example (Assignment 2, Q6):
```javascript
db.Employee.updateOne(
    { firstName: "Kevin", designation: "Supervisor" },
    { $set: { designation: "Manager" } }
)
```

**Update using a regex filter**
```javascript
db.<collection>.updateOne(
    { <field>: /^<text>/ },
    { $set: { "<array_field>.<array>.<field>": <value> } }
)
```
Example (Assignment 1, Q5):
```javascript
db.Film.updateOne(
    { title: /^T/ },
    { $set: { "releaseDetails.0.rating": 8.0 } }
)
```

**Verify after update**
```javascript
db.<collection>.findOne({ <filter_field>: <value> })
```
Example:
```javascript
db.Actor.findOne({ actorId: 1 })
```

[Back to top](#mongodb-query-reference-guide)

---

## 9. Update Operators

**`$set`: set or change a field**
```javascript
{ $set: { <field>: <value> } }
```
Example:
```javascript
db.Employee.updateOne({ employeeId: 105 }, { $set: { designation: "Senior Manager" } })
```

**`$inc`: increase (or decrease with a negative number)**
```javascript
{ $inc: { <field>: <n> } }
```
Example:
```javascript
db.Employee.updateOne({ employeeId: 101 }, { $inc: { experience: 1, salary: -500 } })
```

**`$unset`: remove a field**
```javascript
{ $unset: { <field>: "" } }
```
Example:
```javascript
db.Transaction.updateMany({}, { $unset: { remark: "" } })
```

**`$rename`: rename a field**
```javascript
{ $rename: { "<old_field>": "<new_field>" } }
```
Example:
```javascript
db.Employee.updateMany({}, { $rename: { "phoneNo": "phone" } })
```

**Update fields inside an embedded document (dot notation)**
```javascript
db.<collection>.updateOne(
    { <filter_field>: <value> },
    {
        $set: {
            "<parent>.<child>": <value>,
            "<parent>.<child>": <value>
        }
    }
)
```
Example (Assignment 1, Q10):
```javascript
db.Actor.updateOne(
    { actorId: 1 },
    {
        $set: {
            "address.street": "Sunset Boulevard",
            "address.pinCode": "90069"
        }
    }
)
```

**Replace a whole embedded document**
```javascript
db.<collection>.updateOne(
    { <filter_field>: <value> },
    {
        $set: {
            <parent>: {
                <field>: <value>,
                <field>: <value>
            }
        }
    }
)
```
Example (Assignment 2, Q8):
```javascript
db.Employee.updateOne(
    { employeeId: 103 },
    {
        $set: {
            address: {
                houseNo: "1",
                street: "Mayor's Manor",
                city: "Pelican Town",
                state: "Ferngill Republic",
                country: "Ferngill",
                pinCode: "100010"
            }
        }
    }
)
```

**Update an array element by index**
```javascript
db.<collection>.updateOne(
    { <filter_field>: <value> },
    { $set: { "<array_field>.<array>.<field>": <value> } }
)
```
Example:
```javascript
db.Film.updateOne(
    { filmId: 1 },
    { $set: { "releaseDetails.0.rating": 9.0 } }
)
```

**`$addToSet`: add to array only if not already present**
```javascript
db.<collection>.updateOne(
    { <filter_field>: <value> },
    { $addToSet: { <array_field>: <value> } }
)
```
Example:
```javascript
db.Film.updateOne({ filmId: 3 }, { $addToSet: { genre: "Musical" } })
```

**`$push`: add to array (allows duplicates)**
```javascript
db.<collection>.updateOne(
    { <filter_field>: <value> },
    { $push: { <array_field>: <value> } }
)
```
Example:
```javascript
db.Film.updateOne(
    { filmId: 2 },
    { $push: { actors: { firstName: "Elizabeth", lastName: "Debicki" } } }
)
```

**`$pull`: remove from array**
```javascript
db.<collection>.updateOne(
    { <filter_field>: <value> },
    { $pull: { <array_field>: <value> } }
)
```
Example:
```javascript
db.Film.updateOne({ filmId: 1 }, { $pull: { genre: "Thriller" } })
```

**Filter with `$elemMatch`, then `$addToSet`**
```javascript
db.<collection>.updateOne(
    {
        <array_field>: {
            $elemMatch: { <field>: <value>, <field>: <value> }
        }
    },
    { $addToSet: { <other_array_field>: <value> } }
)
```
Example (Assignment 1, Q11):
```javascript
db.Film.updateOne(
    {
        directors: {
            $elemMatch: { firstName: "Christopher", lastName: "Nolan" }
        }
    },
    { $addToSet: { genre: "Mystery" } }
)
```

**Upsert (insert if no match)**
```javascript
db.<collection>.updateOne(
    { <filter_field>: <value> },
    { $set: { <field>: <value> } },
    { upsert: true }
)
```
Example:
```javascript
db.Employee.updateOne(
    { employeeId: 110 },
    { $set: { firstName: "Abigail", designation: "Cashier" } },
    { upsert: true }
)
```

[Back to top](#mongodb-query-reference-guide)

---

## 10. Delete

**Delete one document**
```javascript
db.<collection>.deleteOne({ <field>: <value> })
```
Example (Assignment 1, Q7):
```javascript
db.Film.deleteOne({ title: "Oppenheimer" })
```

**Delete one with multiple conditions**
```javascript
db.<collection>.deleteOne({
    <field>: <value>,
    <field>: <value>
})
```
Example (Assignment 1, Q8):
```javascript
db.Actor.deleteOne({ firstName: "Cillian", lastName: "Murphy" })
```

**Delete many documents**
```javascript
db.<collection>.deleteMany({ <field>: <value> })
```
Example:
```javascript
db.Transaction.deleteMany({ "payment.type": "Cash" })
```

**Delete using a comparison**
```javascript
db.<collection>.deleteMany({ <field>: { $gt: <value> } })
```
Example (Assignment 1, Q9):
```javascript
db.Actor.deleteMany({ age: { $gt: 55 } })
```

**Delete using a regex**
```javascript
db.<collection>.deleteMany({ <field>: /^<text>/ })
```
Example (Assignment 2, Q11):
```javascript
db.Employee.deleteMany({ firstName: /^K/ })
```

**Delete by date plus another field**
```javascript
db.<collection>.deleteOne({
    <field>: <value>,
    <date_field>: ISODate("<date>")
})
```
Example (Assignment 2, Q10):
```javascript
db.Transaction.deleteOne({
    name: "Joel",
    transactionDate: ISODate("2024-01-10")
})
```

**Delete all documents in a collection**
```javascript
db.<collection>.deleteMany({})
```

**Drop collection / database**
```javascript
db.<collection>.drop()
db.dropDatabase()
```

**Verify after delete**
```javascript
db.<collection>.find({ <field>: <value> })
```
Example:
```javascript
db.Film.find({ title: "Oppenheimer" })
```

[Back to top](#mongodb-query-reference-guide)

---

## 11. Aggregation

**Sum of a field across all documents**
```javascript
db.<collection>.aggregate([
    {
        $group: {
            _id: null,
            <result_name>: { $sum: "$<field>" }
        }
    }
])
```
Example (Assignment 3, Q6):
```javascript
db.Transaction.aggregate([
    {
        $group: {
            _id: null,
            totalAmountPaid: { $sum: "$payment.totalAmount" }
        }
    }
])
```

**Sum grouped by a field**
```javascript
db.<collection>.aggregate([
    {
        $group: {
            _id: "$<group_field>",
            <result_name>: { $sum: "$<field>" }
        }
    }
])
```
Example (Assignment 3, Q7):
```javascript
db.Transaction.aggregate([
    {
        $group: {
            _id: "$payment.type",
            total: { $sum: "$payment.totalAmount" }
        }
    }
])
```

**Other accumulators** (use in place of `$sum`)
```javascript
{ $avg:   "$<field>" }
{ $min:   "$<field>" }
{ $max:   "$<field>" }
{ $first: "$<field>" }
{ $last:  "$<field>" }
{ $push:  "$<field>" }      // collect values into an array
{ $sum: 1 }                 // count documents in each group
```
Example (several accumulators in one `$group`):
```javascript
db.Employee.aggregate([
    {
        $group: {
            _id: "$designation",
            headcount: { $sum: 1 },
            avgSalary: { $avg: "$salary" },
            maxSalary: { $max: "$salary" }
        }
    }
])
```

**Filter, then group**
```javascript
db.<collection>.aggregate([
    { $match: { <field>: <value> } },
    {
        $group: {
            _id: "$<group_field>",
            <result_name>: { $sum: "$<field>" }
        }
    }
])
```
Example:
```javascript
db.Transaction.aggregate([
    { $match: { "payment.paymentSuccessful": true } },
    {
        $group: {
            _id: "$payment.type",
            total: { $sum: "$payment.totalAmount" }
        }
    }
])
```

**Group, then sort the result**
```javascript
db.<collection>.aggregate([
    { $group: { _id: "$<group_field>", <result_name>: { $sum: "$<field>" } } },
    { $sort: { <result_name>: -1 } }
])
```
Example:
```javascript
db.Transaction.aggregate([
    { $group: { _id: "$payment.type", total: { $sum: "$payment.totalAmount" } } },
    { $sort: { total: -1 } }
])
```

[Back to top](#mongodb-query-reference-guide)

---

## 12. Aggregation Stages

**`$match`: filter**
```javascript
{ $match: { <field>: <value> } }
{ $match: { <field>: { $gt: <value> } } }
{ $match: { "<parent>.<child>": { $gt: <value> } } }
```
Example:
```javascript
{ $match: { "payment.totalAmount": { $gt: 500 } } }
```

**`$group`: group and calculate**
```javascript
{ $group: { _id: "$<field>", <result_name>: { $sum: "$<field>" } } }
```
Example:
```javascript
{ $group: { _id: "$transactionDetails.itemName", totalQty: { $sum: "$transactionDetails.quantity" } } }
```

**`$project`: choose or rename output fields**
```javascript
{ $project: { _id: 0, <field>: 1, <new_name>: "$<parent>.<child>" } }
```
Example:
```javascript
{ $project: { _id: 0, name: 1, amount: "$payment.totalAmount" } }
```

**`$sort`**
```javascript
{ $sort: { <field>: 1 } }       // 1 ascending, -1 descending
```
Example:
```javascript
{ $sort: { amount: -1 } }
```

**`$limit` / `$skip`**
```javascript
{ $limit: <n> }
{ $skip: <n> }
```
Example:
```javascript
{ $limit: 3 }
```

**`$unwind`: split an array into one document per element**
```javascript
{ $unwind: "$<array_field>" }
```
Example:
```javascript
{ $unwind: "$genre" }
```

**`$count`**
```javascript
{ $count: "<result_name>" }
```
Example:
```javascript
{ $count: "totalTransactions" }
```

**`$lookup`: join with another collection**
```javascript
{
    $lookup: {
        from: "<other_collection>",
        localField: "<field_in_this_collection>",
        foreignField: "<field_in_other_collection>",
        as: "<output_array_name>"
    }
}
```
Example:
```javascript
{
    $lookup: {
        from: "Employee",
        localField: "name",
        foreignField: "firstName",
        as: "employee"
    }
}
```

**Full join pipeline: `$match`, `$lookup`, `$unwind`, `$project`**
```javascript
db.<collection>.aggregate([
    { $match: { <field>: { $gt: <value> } } },
    {
        $lookup: {
            from: "<other_collection>",
            localField: "<field_in_this_collection>",
            foreignField: "<field_in_other_collection>",
            as: "<alias>"
        }
    },
    { $unwind: "$<alias>" },
    {
        $project: {
            _id: 0,
            <output_name>: "$<alias>.<field>"
        }
    }
])
```
Example (Assignment 3, Q9):
```javascript
db.Transaction.aggregate([
    { $match: { "payment.totalAmount": { $gt: 500 } } },
    {
        $lookup: {
            from: "Employee",
            localField: "name",
            foreignField: "firstName",
            as: "employee"
        }
    },
    { $unwind: "$employee" },
    {
        $project: {
            _id: 0,
            designation: "$employee.designation"
        }
    }
])
```

[Back to top](#mongodb-query-reference-guide)

---

## 13. MapReduce

**Total of a field for one particular value**
```javascript
db.<collection>.mapReduce(
    function() {
        if (this.<parent>.<field> == "<value>")
            emit(this.<parent>.<field>, this.<parent>.<number_field>)
    },
    function(key, values) {
        return Array.sum(values)
    },
    { out: "<output_collection>" }
)

db.<output_collection>.find().pretty()
```
Example (Assignment 3, Q10):
```javascript
db.Transaction.mapReduce(
    function() {
        if (this.transactionDetails.itemName == "Laptop")
            emit(this.transactionDetails.itemName, this.transactionDetails.quantity)
    },
    function(key, values) {
        return Array.sum(values)
    },
    { out: "item_quantity" }
)

db.item_quantity.find().pretty()
```

**Total per group (no `if`, groups every value)**
```javascript
db.<collection>.mapReduce(
    function() { emit(this.<group_field>, this.<number_field>) },
    function(key, values) { return Array.sum(values) },
    { out: "<output_collection>" }
)

db.<output_collection>.find().pretty()
```
Example (quantity sold for every item):
```javascript
db.Transaction.mapReduce(
    function() { emit(this.transactionDetails.itemName, this.transactionDetails.quantity) },
    function(key, values) { return Array.sum(values) },
    { out: "qty_per_item" }
)

db.qty_per_item.find().pretty()
```

**Count per group**
```javascript
db.<collection>.mapReduce(
    function() { emit(this.<group_field>, 1) },
    function(key, values) { return Array.sum(values) },
    { out: "<output_collection>" }
)
```
Example (number of transactions per payment type):
```javascript
db.Transaction.mapReduce(
    function() { emit(this.payment.type, 1) },
    function(key, values) { return Array.sum(values) },
    { out: "txn_count_by_type" }
)
```

**Flow**
```text
Documents -> MAP (key, value pairs) -> SHUFFLE (group same keys) -> REDUCE -> Final result
```

[Back to top](#mongodb-query-reference-guide)

---

## 14. Dates

**Date value**
```javascript
ISODate("<date>")
```
Example:
```javascript
ISODate("2024-01-10")
```

**Filter by date**
```javascript
db.<collection>.find({ <date_field>: ISODate("<date>") })
```
Example:
```javascript
db.Transaction.find({ transactionDate: ISODate("2024-01-11") })
```

**Date range**
```javascript
db.<collection>.find({
    <date_field>: {
        $gte: ISODate("<date>"),
        $lte: ISODate("<date>")
    }
})
```
Example:
```javascript
db.Transaction.find({
    transactionDate: {
        $gte: ISODate("2024-01-10"),
        $lte: ISODate("2024-01-11")
    }
})
```

**Latest / earliest by date**
```javascript
db.<collection>.find().sort({ <date_field>: -1 }).limit(1)   // latest
db.<collection>.find().sort({ <date_field>: 1 }).limit(1)    // earliest
```
Example:
```javascript
db.Employee.find({}, { _id: 0, firstName: 1, dateOfJoining: 1 }).sort({ dateOfJoining: 1 }).limit(1)
```

[Back to top](#mongodb-query-reference-guide)

---

## 15. Mix and Match: Combining Functions

Every query is built from the same few blocks: **filter** (`find` / `$match`), **projection** (which fields), **sort**, **limit**, and for aggregation **`$group`**, **`$lookup`**, **`$unwind`**, **`$project`**. Snap them together in this order:

```text
find( FILTER , PROJECTION ).sort( ... ).limit( ... )

aggregate([ $match -> $lookup -> $unwind -> $group -> $project -> $sort -> $limit ])
```

**Filter + OR + projection + sort**
```javascript
db.<collection>.find(
    { $or: [ { <field>: <value> }, { <field>: <value> } ] },
    { _id: 0, <field>: 1, <field>: 1 }
).sort({ <field>: -1 })
```
Example (Supervisors or Floor Managers, only name and designation, highest salary first):
```javascript
db.Employee.find(
    { $or: [ { designation: "Supervisor" }, { designation: "Floor Manager" } ] },
    { _id: 0, firstName: 1, designation: 1, salary: 1 }
).sort({ salary: -1 })
```

**Regex + comparison + projection + limit**
```javascript
db.<collection>.find(
    { <field>: /<text>$/, <field>: { $gt: <value> } },
    { _id: 0, <field>: 1 }
).limit(<n>)
```
Example (first name ends with "a" AND salary above 40000):
```javascript
db.Employee.find(
    { firstName: /a$/, salary: { $gt: 40000 } },
    { _id: 0, firstName: 1, salary: 1 }
).limit(5)
```

**Embedded field + date range + sort + limit**
```javascript
db.<collection>.find({
    "<parent>.<child>": <value>,
    <date_field>: { $gte: ISODate("<date>") }
}).sort({ <date_field>: -1 }).limit(<n>)
```
Example (latest 2 successful credit transactions from 10 Jan 2024 onwards):
```javascript
db.Transaction.find({
    "payment.type": "Credit",
    "payment.paymentSuccessful": true,
    transactionDate: { $gte: ISODate("2024-01-10") }
}).sort({ transactionDate: -1 }).limit(2)
```

**Cursor + filter + projection + sort**
```javascript
var cursor = db.<collection>.find({ <filter> }, { _id: 0, <field>: 1 }).sort({ <field>: 1 })

cursor.forEach(printjson)
```
Example (high earners, names only, A to Z):
```javascript
var cursor = db.Employee.find({ salary: { $gte: 45000 } }, { _id: 0, firstName: 1 }).sort({ firstName: 1 })

cursor.forEach(printjson)
```

**Count + operator + regex**
```javascript
db.<collection>.countDocuments({ <field>: /^<text>/, <field>: { $gt: <value> } })
```
Example (films starting with "T" released after 2005):
```javascript
db.Film.countDocuments({ title: /^T/, year: { $gt: 2005 } })
```

**`updateMany` + filter + `$inc` + `$set` together**
```javascript
db.<collection>.updateMany(
    { <field>: <value> },
    {
        $inc: { <field>: <n> },
        $set: { <field>: <value> }
    }
)
```
Example (raise Floor Manager salary by 2000 and update designation):
```javascript
db.Employee.updateMany(
    { designation: "Floor Manager" },
    {
        $inc: { salary: 2000 },
        $set: { designation: "Senior Floor Manager" }
    }
)
```

**`updateOne` + `$elemMatch` filter + `$set` using dot notation**
```javascript
db.<collection>.updateOne(
    { <array_field>: { $elemMatch: { <field>: <value> } } },
    { $set: { "<parent>.<array>.<field>": <value> } }
)
```
Example (set rating of the first film that has Christopher Nolan as director):
```javascript
db.Film.updateOne(
    { directors: { $elemMatch: { firstName: "Christopher" } } },
    { $set: { "releaseDetails.0.rating": 9.0 } }
)
```

**`deleteMany` + regex + comparison**
```javascript
db.<collection>.deleteMany({
    <field>: /^<text>/,
    <field>: { $lt: <value> }
})
```
Example (delete employees whose name starts with "K" and salary below 50000):
```javascript
db.Employee.deleteMany({
    firstName: /^K/,
    salary: { $lt: 50000 }
})
```

**`$match` + `$group` + `$sort` + `$limit`**
```javascript
db.<collection>.aggregate([
    { $match: { <field>: <value> } },
    { $group: { _id: "$<group_field>", <result_name>: { $sum: "$<field>" } } },
    { $sort: { <result_name>: -1 } },
    { $limit: <n> }
])
```
Example (top payment type by total money, successful payments only):
```javascript
db.Transaction.aggregate([
    { $match: { "payment.paymentSuccessful": true } },
    { $group: { _id: "$payment.type", total: { $sum: "$payment.totalAmount" } } },
    { $sort: { total: -1 } },
    { $limit: 1 }
])
```

**`$unwind` + `$group` (count items inside an array)**
```javascript
db.<collection>.aggregate([
    { $unwind: "$<array_field>" },
    { $group: { _id: "$<array_field>", count: { $sum: 1 } } },
    { $sort: { count: -1 } }
])
```
Example (how many films per genre):
```javascript
db.Film.aggregate([
    { $unwind: "$genre" },
    { $group: { _id: "$genre", count: { $sum: 1 } } },
    { $sort: { count: -1 } }
])
```

**`$match` + `$lookup` + `$unwind` + `$project` + `$sort`**
```javascript
db.<collection>.aggregate([
    { $match: { <field>: { $gt: <value> } } },
    { $lookup: { from: "<other>", localField: "<f1>", foreignField: "<f2>", as: "<alias>" } },
    { $unwind: "$<alias>" },
    { $project: { _id: 0, <field>: 1, <new_name>: "$<alias>.<field>" } },
    { $sort: { <field>: -1 } }
])
```
Example (who bought something above Rs. 500, with their designation, biggest purchase first):
```javascript
db.Transaction.aggregate([
    { $match: { "payment.totalAmount": { $gt: 500 } } },
    { $lookup: { from: "Employee", localField: "name", foreignField: "firstName", as: "employee" } },
    { $unwind: "$employee" },
    { $project: { _id: 0, name: 1, amount: "$payment.totalAmount", designation: "$employee.designation" } },
    { $sort: { amount: -1 } }
])
```

**`$match` + `$count`**
```javascript
db.<collection>.aggregate([
    { $match: { <field>: { $gt: <value> } } },
    { $count: "<result_name>" }
])
```
Example:
```javascript
db.Transaction.aggregate([
    { $match: { "payment.totalAmount": { $gt: 500 } } },
    { $count: "bigTransactions" }
])
```

**Result of one query feeding the next (two steps)**
```javascript
var <variable> = db.<collection>.findOne({ <field>: <value> }).<field>

db.<other_collection>.find({ <field>: <variable> })
```
Example (find the Employee named in transaction 201, then print their record):
```javascript
var buyer = db.Transaction.findOne({ transactionId: 201 }).name

db.Employee.find({ firstName: buyer })
```

[Back to top](#mongodb-query-reference-guide)

---

## 16. Quick Cheat Sheet

| Task | Syntax |
|---|---|
| Use / create DB | `use <db>` |
| Create collection | `db.createCollection("<collection>")` |
| Insert one | `db.<collection>.insertOne({ })` |
| Insert many | `db.<collection>.insertMany([ { }, { } ])` |
| Find all | `db.<collection>.find()` |
| Find with filter | `db.<collection>.find({ <field>: <value> })` |
| Find one | `db.<collection>.findOne({ <field>: <value> })` |
| Projection | `db.<collection>.find({}, { _id: 0, <field>: 1 })` |
| Sort | `.sort({ <field>: 1 })` or `.sort({ <field>: -1 })` |
| Limit | `.limit(<n>)` |
| Count | `db.<collection>.countDocuments({ })` |
| Update one | `db.<collection>.updateOne({ filter }, { $set: { } })` |
| Update many | `db.<collection>.updateMany({ filter }, { $set: { } })` |
| Increment | `{ $inc: { <field>: <n> } }` |
| Add to array (no duplicates) | `{ $addToSet: { <field>: <value> } }` |
| Delete one | `db.<collection>.deleteOne({ filter })` |
| Delete many | `db.<collection>.deleteMany({ filter })` |
| Group and sum | `db.<collection>.aggregate([ { $group: { _id: "$<field>", total: { $sum: "$<field>" } } } ])` |
| Join | `{ $lookup: { from, localField, foreignField, as } }` |
| MapReduce | `db.<collection>.mapReduce(mapFn, reduceFn, { out: "<name>" })` |

**Operator quick list**

| Group | Operators |
|---|---|
| Comparison | `$eq` `$ne` `$gt` `$gte` `$lt` `$lte` `$in` `$nin` |
| Logical | `$and` `$or` `$not` `$nor` |
| Array | `$elemMatch` `$size` `$all` |
| Update | `$set` `$unset` `$inc` `$rename` `$push` `$pull` `$addToSet` |
| Aggregation stages | `$match` `$group` `$project` `$sort` `$limit` `$skip` `$unwind` `$lookup` `$count` |
| Accumulators | `$sum` `$avg` `$min` `$max` `$first` `$last` `$push` |

[Back to top](#mongodb-query-reference-guide)
