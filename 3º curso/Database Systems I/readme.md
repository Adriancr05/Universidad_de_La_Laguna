# Database Systems I

| **Year**       | 3rd · Winter semester · 2025/2026 · Erasmus+ at UHK       |
| -------------- | --------------------------------------------------------- |
| **Credits**    | 6 ECTS · KIKM/ADBS                                        |
| **Department** | Department of Informatics and Quantitative Methods (KIKM) |

Course taken during my Erasmus+ exchange at the **University of Hradec Králové** (Czech Republic), taught entirely in English. It introduces database systems and their data models, with a focus on the **relational model**: from the conceptual design of a database to its implementation and querying in **SQL** on **Microsoft SQL Server**.

## Syllabus

| Topic | Content |
|-------|---------|
| 1. Introduction | History of databases and their data models. Limitations of relational databases and the motivation for **NoSQL**. |
| 2. Conceptual modelling | **Entity-relationship** model, enhanced ER and UML class diagrams. Modelling tools. |
| 3. Relational model | Relations, referential integrity and **normalisation** (1NF, 2NF, 3NF). |
| 4. Transformation | From the conceptual model to the relational model. Logical and physical design. |
| 5. Relational algebra | Basic operators of relational algebra. |
| 6. SQL: data definition | Tables with integrity constraints. |
| 7. SQL: queries | Simple queries, grouping and **aggregate functions**. |
| 8. SQL: multi-table queries | **Joins** and **subqueries**. |
| 9. SQL: views and data modification | **Views**, `INSERT`, `UPDATE`, `DELETE` and transactions. |
| 10. SQL: procedures and triggers | Stored procedures and triggers. |
| 11. NoSQL databases | Common principles and data models, compared with relational databases. |

## Class work: air ticket booking system

📁 [`Air Ticket Booking System/`](Air%20Ticket%20Booking%20System)

A case study that goes through the whole design process during the seminars:

1. **ER modelling** ([diagram](Air%20Ticket%20Booking%20System/Air%20Ticket%20Booking%20System%20%28ER%20Modeling%29/Air%20Ticket%20Booking%20System.pdf)): customers, passengers, bookings, payments, flights, aircraft and administrators. The diagram includes composite attributes (name, address), a multivalued attribute (phone), a derived attribute (flight duration), weak entities and 1:1, 1:M and M:N relationships.
2. **Transformation to the relational model** ([`AirTicketBookingSystem.sql`](Air%20Ticket%20Booking%20System/Air%20Ticket%20Booking%20System%20%28Transformations%29/AirTicketBookingSystem.sql)):
   - Composite attributes are expanded into columns, and the address becomes its own table.
   - The M:N relationship between bookings and passengers is resolved with the associative table `BookingPassenger`.
   - The 1:1 relationship between booking and payment becomes a `UNIQUE` foreign key.
   - The flight duration is a **computed column**.
   
   The same script fills in the tables and runs sorting, filtering, update, delete and aggregate queries. The screenshots show their results.

The `ER Modeling` folder also contains two SQL exercises from the first seminars: basic queries and aggregate functions on a product table (`Products.sql`), and inner, left, right and full outer joins (`Orders.sql`).

## Final project: appointment scheduling for a cleaning company

📁 [`Appointment Scheduling/`](Appointment%20Scheduling) · 📄 [Report](Appointment%20Scheduling/Appointment%20Scheduling.pdf)

Design and implementation of a database for a cleaning company that schedules appointments with its clients. The [ER diagram](Appointment%20Scheduling/Entity%20Relationship%20Diagram.png) models the clients with a composite name and address and a multivalued phone, appointments with a composite date and a derived duration, and the employees assigned to each appointment:

![Entity relationship diagram](Appointment%20Scheduling/Entity%20Relationship%20Diagram.png)

It is transformed into the following tables:

| Entity | Role |
|--------|------|
| `Client` | Customers, with a composite address. |
| `Service` | Types of cleaning offered and their base price. |
| `SpecialistEquipment` | Equipment that some appointments need (optional). |
| `Appointment` | Date, time, price, client, service and, if needed, equipment. |
| `Employee` | Staff and their skill level. |
| `AppointmentEmployee` | Weak entity that resolves the M:N relationship between appointments and employees. |

[`Appointment Scheduling.sql`](Appointment%20Scheduling/Appointment%20Scheduling.sql) creates the tables with their primary and foreign keys, fills them with test data and defines the two views required by the assignment:
- `vw_ServiceRevenue_2014H1`: **total revenue for each type of service** in the first half of 2014.
- `vw_ClientSchedule`: the **schedule of a specific client**, with the details of any specialist equipment required. It uses a `LEFT JOIN` so that appointments without equipment are also shown.

The [`Screenshots/`](Appointment%20Scheduling/Screenshots) folder shows the result in SQL Server Management Studio: the [filled tables](Appointment%20Scheduling/Screenshots/Tables.png), the [revenue per service](Appointment%20Scheduling/Screenshots/Total%20Revenue.png) and the [schedule of one client](Appointment%20Scheduling/Screenshots/Specific%20Client.png).

**Technologies:** SQL · Microsoft SQL Server · draw.io
