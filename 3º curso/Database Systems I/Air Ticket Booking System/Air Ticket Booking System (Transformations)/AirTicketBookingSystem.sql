CREATE DATABASE AirTicketBookingSystem;
USE AirTicketBookingSystem;

CREATE TABLE Customer (
    CustomerID INT IDENTITY PRIMARY KEY,
    FirstName VARCHAR(100),
    Surname VARCHAR(100),
    Age INT,
    Phone VARCHAR(20),
    Email VARCHAR(150) UNIQUE
);

CREATE TABLE Address (
    AddressID INT IDENTITY PRIMARY KEY,
    CustomerID INT NOT NULL,
    Street VARCHAR(200),
    City VARCHAR(100),
    State VARCHAR(100),
    Country VARCHAR(100),
    FOREIGN KEY (CustomerID) REFERENCES Customer(CustomerID)
        ON DELETE CASCADE
);

CREATE TABLE Passenger (
    PassengerID INT IDENTITY PRIMARY KEY,
    FirstName VARCHAR(100),
    Surname VARCHAR(100),
    Gender VARCHAR(20),
    Age INT,
    PassportNumber VARCHAR(50) UNIQUE
);

CREATE TABLE Admin (
    AdminID INT IDENTITY PRIMARY KEY,
    FirstName VARCHAR(100),
    Surname VARCHAR(100),
    Email VARCHAR(150) UNIQUE,
    Role VARCHAR(50)
);

CREATE TABLE Aircraft (
    AircraftID INT IDENTITY PRIMARY KEY,
    Model VARCHAR(100),
    Manufacturer VARCHAR(100),
    Capacity INT
);

CREATE TABLE Flight (
    FlightID INT IDENTITY PRIMARY KEY,
    FlightNumber VARCHAR(50) UNIQUE,
    Airline VARCHAR(100),
    Source VARCHAR(100),
    Destination VARCHAR(100),
    DepartureTime DATETIME,
    ArrivalTime DATETIME,
    Duration AS DATEDIFF(MINUTE, DepartureTime, ArrivalTime), -- Derived attribute
    AircraftID INT NOT NULL,
    AdminID INT NOT NULL,
    FOREIGN KEY (AircraftID) REFERENCES Aircraft(AircraftID),
    FOREIGN KEY (AdminID) REFERENCES Admin(AdminID)
);

CREATE TABLE Booking (
    BookingID INT IDENTITY PRIMARY KEY,
    CustomerID INT NOT NULL,
    FlightID INT NOT NULL,
    BookingDate DATE,
    SeatNumber VARCHAR(10),
    TotalFare DECIMAL(10,2),
    PaymentStatus VARCHAR(20),
    FOREIGN KEY (CustomerID) REFERENCES Customer(CustomerID),
    FOREIGN KEY (FlightID) REFERENCES Flight(FlightID)
);

CREATE TABLE BookingPassenger (
    BookingID INT NOT NULL,
    PassengerID INT NOT NULL,
    PRIMARY KEY (BookingID, PassengerID),
    FOREIGN KEY (BookingID) REFERENCES Booking(BookingID) ON DELETE CASCADE,
    FOREIGN KEY (PassengerID) REFERENCES Passenger(PassengerID) ON DELETE CASCADE
);

CREATE TABLE Payment (
    PaymentID INT IDENTITY PRIMARY KEY,
    BookingID INT NOT NULL UNIQUE, -- (1:1)
    PaymentDate DATE,
    PaymentMode VARCHAR(50),
    Amount DECIMAL(10,2),
    FOREIGN KEY (BookingID) REFERENCES Booking(BookingID)
);

INSERT INTO Aircraft (Model, Manufacturer, Capacity)
VALUES ('A320', 'Airbus', 180);

INSERT INTO Admin (FirstName, Surname, Email, Role)
VALUES ('Jane', 'Doe', 'jane.doe@air.com', 'Manager');

INSERT INTO Customer (FirstName, Surname, Age, Phone, Email) 
VALUES ('John', 'Smith', 28, '555-1234', 'john.smith@mail.com');

INSERT INTO Customer (FirstName, Surname, Age, Phone, Email) 
VALUES ('Emily', 'Brown', 34, '555-5678', 'emily.brown@mail.com');

INSERT INTO Customer (FirstName, Surname, Age, Phone, Email) 
VALUES ('David', 'Lee', 42, '555-9876', 'david.lee@mail.com');

SELECT * FROM Customer ORDER BY CustomerID;
SELECT * FROM Customer ORDER BY FirstName;
SELECT * FROM Customer ORDER BY Surname;
SELECT * FROM Customer ORDER BY Age;

SELECT * FROM Customer ORDER BY CustomerID DESC;
SELECT * FROM Customer ORDER BY FirstName DESC;
SELECT * FROM Customer ORDER BY Age DESC;

SELECT * FROM Customer WHERE CustomerID = 1;

UPDATE Customer
SET Phone = '555-2222'
WHERE CustomerID = 3;

SELECT * FROM Customer WHERE CustomerID = 3;

DELETE FROM Customer WHERE CustomerID = 1;

SELECT * FROM Customer;

SELECT COUNT(*) FROM Customer;

INSERT INTO Passenger (FirstName, Surname, Gender, Age, PassportNumber) 
VALUES ('Alice', 'Miller', 'Female', 23, 'P12345');

INSERT INTO Passenger (FirstName, Surname, Gender, Age, PassportNumber) 
VALUES ('Mark', 'Johnson', 'Male', 31, 'P54321');

INSERT INTO Passenger (FirstName, Surname, Gender, Age, PassportNumber) 
VALUES ('Nina', 'Chen', 'Female', 29, 'P11223');

SELECT * FROM Passenger ORDER BY Age;
SELECT * FROM Passenger ORDER BY Gender DESC;

SELECT * FROM Passenger WHERE PassportNumber = 'P54321';

UPDATE Passenger
SET Age = 32
WHERE PassengerID = 102;

SELECT * FROM Passenger WHERE PassengerID = 102;

DELETE FROM Passenger WHERE PassengerID = 101;
SELECT * FROM Passenger;

SET IDENTITY_INSERT Flight ON;

INSERT INTO Flight (FlightID, FlightNumber, Airline, Source, Destination, DepartureTime, ArrivalTime, AircraftID, AdminID) 
VALUES (501, 'AA101', 'American Airlines', 'New York', 'London', '2025-01-01 08:00', '2025-01-01 20:00', 1, 1);

INSERT INTO Flight (FlightID, FlightNumber, Airline, Source, Destination, DepartureTime, ArrivalTime, AircraftID, AdminID) 
VALUES (502, 'BA220', 'British Airways', 'London', 'Paris', '2025-01-02 09:00', '2025-01-02 10:30', 1, 1);

INSERT INTO Flight (FlightID, FlightNumber, Airline, Source, Destination, DepartureTime, ArrivalTime, AircraftID, AdminID) 
VALUES (503, 'DL330', 'Delta', 'Paris', 'Rome', '2025-01-03 14:00', '2025-01-03 16:00', 1, 1);

SET IDENTITY_INSERT Flight OFF;

SELECT * FROM Flight ORDER BY Airline;
SELECT * FROM Flight ORDER BY DepartureTime DESC;

SELECT * FROM Flight WHERE FlightNumber = 'BA220';

UPDATE Flight
SET Destination = 'Madrid'
WHERE FlightID = 503;

SELECT * FROM Flight WHERE FlightID = 503;

DELETE FROM Flight WHERE FlightID = 501;
SELECT * FROM Flight;

INSERT INTO Booking (CustomerID, FlightID, BookingDate, SeatNumber, TotalFare, PaymentStatus) 
VALUES (2, 502, '2025-01-01', '14A', 350.00, 'Paid');

INSERT INTO Booking (CustomerID, FlightID, BookingDate, SeatNumber, TotalFare, PaymentStatus) 
VALUES (3, 503, '2025-01-02', '9C', 220.00, 'Pending');

INSERT INTO Booking (CustomerID, FlightID, BookingDate, SeatNumber, TotalFare, PaymentStatus) 
VALUES (2, 503, '2025-01-03', '22D', 240.00, 'Paid');

SELECT * FROM Booking ORDER BY TotalFare;
SELECT * FROM Booking ORDER BY PaymentStatus DESC;

SELECT * FROM Booking WHERE BookingID = 1;

UPDATE Booking
SET TotalFare = 260.00
WHERE BookingID = 9003;

SELECT * FROM Booking WHERE BookingID = 3;

DELETE FROM Booking WHERE BookingID = 2;
SELECT * FROM Booking;

SELECT MIN(TotalFare) FROM Booking;
SELECT MAX(TotalFare) FROM Booking;

SELECT COUNT(*) FROM Booking;

SELECT SUM(TotalFare) FROM Booking;
SELECT AVG(TotalFare) FROM Booking;

SELECT * FROM Booking WHERE TotalFare BETWEEN 200 AND 300;

SELECT TotalFare AS FareAmount FROM Booking;
