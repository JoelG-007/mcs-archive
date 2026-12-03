# Assignment 3 – MongoDB: Queries and Aggregation

**Database:** Company

## 1. Find Employees Having Designation as Either Supervisor or Floor Manager

```javascript
db.Employee.find(
    {
        $or: [
            { designation: "Supervisor" },
            { designation: "Floor Manager" }
        ]
    },
    { _id: 0 }
)
```

## 2. Find Employees Whose First Name Ends with "a" and Display Output in JSON Format

```javascript
db.Employee.find(
    { firstName: /a$/ }
).forEach(doc => print(JSON.stringify(doc, null, 2)))
```

## 3. Display Employees Whose Salary Is Greater Than 2000 Using a Cursor

```javascript
var cursor = db.Employee.find(
    { salary: { $gte: 2000 } }
)

cursor.forEach(printjson)
```

## 4. Sort Employees in Descending Order of Designation

```javascript
var cursor = db.Employee.find(
    {},
    { _id: 0 }
).sort({ designation: -1 })

cursor.forEach(printjson)
```

## 5. Count the Total Number of Employees

```javascript
db.Employee.countDocuments()
```

## 6. Calculate the Sum of Total Amount Paid for All Transactions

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

## 7. Calculate the Sum of Total Amount Paid for Each Payment Type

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

## 8. Find the Transaction ID of the Latest Transaction

```javascript
db.Transaction.find(
    {},
    { _id: 0, transactionId: 1 }
).sort({ transactionDate: -1 }).limit(1)
```

## 9. Find Designations of Employees Who Made Transactions Greater Than Rs. 500

```javascript
db.Transaction.aggregate([
    {
        $match: {
            "payment.totalAmount": { $gt: 500 }
        }
    },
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

## 10. Find Total Quantity of a Particular Item Sold Using MapReduce

**Example: Laptop**

```javascript
db.Transaction.mapReduce(
    function() {
        if (this.transactionDetails.itemName == "Laptop")
            emit(this.transactionDetails.itemName,
                 this.transactionDetails.quantity)
    },
    function(key, values) {
        return Array.sum(values)
    },
    { out: "item_quantity" }
)

db.item_quantity.find().pretty()
```

## How MapReduce Works

```text
       MAP
   Documents
       |
       v
  Key-Value Pairs
       |
       v
     SHUFFLE
       |
       v
 Group Same Keys
       |
       v
     REDUCE
       |
       v
  Final Result
```
