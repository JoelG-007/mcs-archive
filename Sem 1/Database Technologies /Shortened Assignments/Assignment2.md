# Assignment 2 – MongoDB: Company Database

## 1. Create Database and Collections

```javascript
use Company

db.createCollection("Employee")
db.createCollection("Transaction")

show collections
```

## 2. Insert Documents into Employee Collection

```javascript
db.Employee.insertMany([
    {
        employeeId: 101,
        firstName: "Joel",
        lastName: "Guedes",
        email: "joel@gmail.com",
        phoneNo: "9876543210",
        address: {
            houseNo: "1",
            street: "Farm Road",
            city: "Pelican Town",
            state: "Ferngill Republic",
            country: "Ferngill",
            pinCode: "100001"
        },
        salary: 50000,
        designation: "Developer",
        experience: 3,
        dateOfJoining: ISODate("2023-06-15"),
        birthDate: ISODate("2002-04-06")
    },
    {
        employeeId: 103,
        firstName: "Emily",
        lastName: "Taylor",
        email: "emily@gmail.com",
        phoneNo: "9876543212",
        address: {
            houseNo: "2",
            street: "Willow Lane",
            city: "Pelican Town",
            state: "Ferngill Republic",
            country: "Ferngill",
            pinCode: "100003"
        },
        salary: 45000,
        designation: "Floor Manager",
        experience: 5,
        dateOfJoining: ISODate("2021-08-20"),
        birthDate: ISODate("1998-03-27")
    },
    {
        employeeId: 105,
        firstName: "Kevin",
        lastName: "Wood",
        email: "kevin@gmail.com",
        phoneNo: "9876543214",
        address: {
            houseNo: "1",
            street: "Cindersap Forest",
            city: "Pelican Town",
            state: "Ferngill Republic",
            country: "Ferngill",
            pinCode: "100005"
        },
        salary: 47000,
        designation: "Supervisor",
        experience: 6,
        dateOfJoining: ISODate("2020-11-18"),
        birthDate: ISODate("1997-07-23")
    }
])
```

## 3. Insert Documents into Transaction Collection

```javascript
db.Transaction.insertMany([
    {
        transactionId: 201,
        transactionDate: ISODate("2024-01-10"),
        name: "Joel",
        transactionDetails: {
            itemId: 1,
            itemName: "Laptop",
            quantity: 1,
            price: 55000
        },
        payment: {
            type: "Debit",
            totalAmount: 55000,
            paymentSuccessful: true
        },
        remark: ""
    },
    {
        transactionId: 202,
        transactionDate: ISODate("2024-01-11"),
        name: "Emily",
        transactionDetails: {
            itemId: 2,
            itemName: "Keyboard",
            quantity: 2,
            price: 1500
        },
        payment: {
            type: "Credit",
            totalAmount: 3000,
            paymentSuccessful: true
        },
        remark: ""
    },
    {
        transactionId: 203,
        transactionDate: ISODate("2024-01-12"),
        name: "Kevin",
        transactionDetails: {
            itemId: 3,
            itemName: "Mouse",
            quantity: 1,
            price: 700
        },
        payment: {
            type: "Cash",
            totalAmount: 700,
            paymentSuccessful: true
        },
        remark: ""
    }
])
```

## 4. Display All Documents

**Employee Collection**
```javascript
db.Employee.find().pretty()
```

**Transaction Collection**
```javascript
db.Transaction.find().pretty()
```

## 5. Increase Salary of All Employees by Rs. 4000

```javascript
db.Employee.updateMany(
    {},
    {
        $inc: { salary: 4000 }
    }
)
```

## 6. Update Designation from Supervisor to Manager

```javascript
db.Employee.updateOne(
    {
        firstName: "Kevin",
        designation: "Supervisor"
    },
    {
        $set: {
            designation: "Manager"
        }
    }
)
```

## 7. Update Designation of Employee ID 105

```javascript
db.Employee.updateOne(
    { employeeId: 105 },
    {
        $set: {
            designation: "Senior Manager"
        }
    }
)
```

## 8. Update Address of Employee ID 103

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

## 9. Update Remark for Transaction ID 201

```javascript
db.Transaction.updateOne(
    { transactionId: 201 },
    {
        $set: {
            remark: "Payment Verified"
        }
    }
)
```

## 10. Delete Transaction Made by Joel on the Given Date

```javascript
db.Transaction.deleteOne({
    name: "Joel",
    transactionDate: ISODate("2024-01-10")
})
```

## 11. Delete All Employees Whose First Name Starts with K

```javascript
db.Employee.deleteMany({
    firstName: /^K/
})
```