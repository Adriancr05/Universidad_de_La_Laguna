--- PROJECT --- 

-- Clients
CREATE TABLE Client (
    ClientID INT IDENTITY PRIMARY KEY,
    FirstName NVARCHAR(50),
    Surname NVARCHAR(50),
    Phone NVARCHAR(50),

    -- Composite Address expanded
    Street NVARCHAR(100),
    City NVARCHAR(100),
    State NVARCHAR(100),
    Country NVARCHAR(100)
);

-- Services
CREATE TABLE Service (
    ServiceID INT IDENTITY PRIMARY KEY,
    ServiceName NVARCHAR(100),
    BasePrice DECIMAL(10,2)
);

-- Specialist Equipment
CREATE TABLE SpecialistEquipment (
    EquipmentID INT IDENTITY PRIMARY KEY,
    EquipmentName NVARCHAR(100),
    Description NVARCHAR(200)
);

-- Employees
CREATE TABLE Employee (
    EmployeeID INT IDENTITY PRIMARY KEY,
    FirstName NVARCHAR(50),
    Surname NVARCHAR(50),
    SkillLevel NVARCHAR(50)
);

-- Appointments
CREATE TABLE Appointment (
    AppointmentID INT IDENTITY PRIMARY KEY,

    -- Composite date expanded
    Day INT,
    Month INT,
    Year INT,

    StartTime TIME,
    EndTime TIME,
    TotalPrice DECIMAL(10,2),

    ClientID INT,
    ServiceID INT,
    EquipmentID INT NULL,

    FOREIGN KEY (ClientID) REFERENCES Client(ClientID),
    FOREIGN KEY (ServiceID) REFERENCES Service(ServiceID),
    FOREIGN KEY (EquipmentID) REFERENCES SpecialistEquipment(EquipmentID)
);

-- Appointment Employees
CREATE TABLE AppointmentEmployee (
    AppointmentID INT,
    EmployeeID INT,

    PRIMARY KEY (AppointmentID, EmployeeID),

    FOREIGN KEY (AppointmentID) REFERENCES Appointment(AppointmentID),
    FOREIGN KEY (EmployeeID) REFERENCES Employee(EmployeeID)
);

-- Clients
INSERT INTO Client (FirstName, Surname, Phone, Street, City, State, Country) VALUES
('John', 'Smith', '555-1111', '12 Oak Street', 'Cedar Town', 'CA', 'USA'),
('Mary', 'Johnson', '555-2222', '88 Pine Road', 'Fairview', 'WA', 'USA'),
('Michael', 'Green', '555-3333', '55 Cedar Lane', 'Hillcrest', 'NY', 'USA');

-- Services
INSERT INTO Service (ServiceName, BasePrice) VALUES
('Standard Cleaning', 80),
('Deep Cleaning', 150),
('Carpet Cleaning', 120),
('Window Washing', 100);

-- Specialist Equipment
INSERT INTO SpecialistEquipment (EquipmentName, Description) VALUES
('Industrial Vacuum', 'High-suction vacuum for carpets'),
('Steam Cleaner', 'Pressurized steam for deep cleaning'),
('Ladder Set', 'Used for window cleaning');

-- Employees
INSERT INTO Employee (FirstName, Surname, SkillLevel) VALUES
('Alice', 'Brown', 'Senior'),
('James', 'Lee', 'Intermediate'),
('Sofia', 'Turner', 'Junior');

-- Appointments
INSERT INTO Appointment (Day, Month, Year, StartTime, EndTime, TotalPrice, ClientID, ServiceID, EquipmentID) VALUES
(12, 1, 2014, '09:00', '11:00', 120, 1, 3, 1),
(5, 2, 2014, '13:00', '15:00', 150, 2, 2, 2),
(18, 3, 2014, '10:00', '12:00', 80, 1, 1, NULL),
(22, 4, 2014, '08:00', '10:00', 100, 3, 4, 3),
(3, 5, 2014, '15:00', '17:00', 120, 2, 3, 1),
(14, 6, 2014, '11:00', '13:00', 150, 1, 2, 2),
(27, 7, 2014, '09:00', '12:00', 100, 3, 4, 3),
(9, 8, 2014, '14:00', '15:30', 80, 2, 1, NULL),
(16, 9, 2014, '10:00', '12:30', 120, 1, 3, 1),
(2, 10, 2014, '09:00', '11:00', 150, 3, 2, 2),
(11, 11, 2014, '08:30', '10:00', 100, 1, 4, 3),
(20, 12, 2014, '13:00', '15:00', 80, 2, 1, NULL);

-- Appointment Employees
INSERT INTO AppointmentEmployee VALUES
(1, 1), (1, 2), (2, 2), (2, 3),
(3, 3), (4, 1), (4, 2), (5, 1),
(6, 2), (6, 3), (7, 1), (8, 3),
(9, 1), (9, 2), (10, 1), (11, 2),
(11, 3), (12, 3);

SELECT * FROM Client;
SELECT * FROM Service;
SELECT * FROM SpecialistEquipment;
SELECT * FROM Employee;
SELECT * FROM Appointment;
SELECT * FROM AppointmentEmployee;

-- Total Revenue View
CREATE VIEW vw_ServiceRevenue_2014H1 AS
SELECT 
    s.ServiceName,
    SUM(a.TotalPrice) AS TotalRevenue
FROM Appointment a
JOIN Service s ON a.ServiceID = s.ServiceID
WHERE a.Year = 2014
  AND a.Month BETWEEN 1 AND 6
GROUP BY s.ServiceName;

SELECT * FROM vw_ServiceRevenue_2014H1

-- Specific Client View

CREATE VIEW vw_ClientSchedule AS
SELECT
    c.FirstName + ' ' + c.Surname AS ClientName,
    a.Day, a.Month, a.Year,
    a.StartTime,
    a.EndTime,
    s.ServiceName,
    e.EquipmentName,
    e.Description AS EquipmentDetails
FROM Appointment a
JOIN Client c ON a.ClientID = c.ClientID
JOIN Service s ON a.ServiceID = s.ServiceID
LEFT JOIN SpecialistEquipment e ON a.EquipmentID = e.EquipmentID;

SELECT * FROM vw_ClientSchedule
WHERE ClientName = 'John Smith';