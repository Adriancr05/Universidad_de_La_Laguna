-- Inner Joins --
create table orders (OrderID int, CustomerID int, OrderDate Date);
create table customers (CustomerID int, CustomerName varchar(20), ContactName varchar(20), Country varchar(10));

insert into orders values (101, 15, '2024-05-20');
insert into orders values (102, 37, '2024-05-21');
insert into orders values (103, 15, '2024-05-22');
insert into orders values (104, 89, '2023-12-01');
insert into orders values (105, 42, '2024-01-15');
insert into orders values (106, 22, '2024-03-08');
insert into orders values (107, 37, '2024-05-23');
insert into orders values (108, 64, '2022-07-04');
insert into orders values (109, 22, '2024-03-09');
insert into orders values (110, 50, '2024-05-24');
insert into orders values (111, 15, '2024-05-25');
insert into orders values (112, 77, '2024-02-14');
insert into orders values (113, 90, '2023-11-28');
insert into orders values (114, 42, '2024-01-16');
insert into orders values (115, 64, '2024-05-20');

insert into customers values (15, 'TechGadgets', 'Alice Smith', 'USA');
insert into customers values (37, 'BloomStore', 'David Wilson', 'UK');
insert into customers values (15, 'FoodPlus', 'Maria Garcia', 'Spain');
insert into customers values (89, 'StyleHub', 'James Brown', 'USA');
insert into customers values (42, 'BookWorld', 'Sarah Chen', 'Canada');
insert into customers values (22, 'AutoPartsCo', 'Robert Taylor', 'Germany');
insert into customers values (77, 'HomeEssentials', 'Lisa Johnson', 'France');
insert into customers values (89, 'SportGear', 'Mike Davis', 'USA');
insert into customers values (90, 'OfficeSupply', 'Emma Wilson', 'UK');
insert into customers values (50, 'EcoFriendly', 'Tom Harris', 'Canada');
insert into customers values (15, 'MusicMasters', 'Sophie Martin', 'France');
insert into customers values (77, 'PetParadise', 'Kevin Lee', 'USA');
insert into customers values (90, 'ArtisanCrafts', 'Anna Kowalski', 'Poland');
insert into customers values (42, 'GlobalImports', 'Chris Wong', 'China');
insert into customers values (64, 'FreshMarket', 'Laura Garcia', 'Mexico');

select orders.OrderID, customers.CustomerName, orders.OrderDate
from orders inner join customers
on orders.CustomerID = customers.CustomerID

-- Left Joins --
create table LeftCustomers (
	CustomerID int,
	CustomerName varchar(20),
	ContactName varchar(20),
	Address varchar(20),
	City varchar(20),
	PostCode int,
	Country varchar(20)
);

create table LeftOrders (
	CustomerID int,
	EmployeeID int,
	ShipperID int,
	OderDate Date,
);

insert into LeftCustomers values (15, 'TechGadgets', 'Alice Smith', '123 Main St', 'New York', 10001, 'USA');
insert into LeftCustomers values (37, 'BloomStore', 'David Wilson', '456 Oak Ave', 'London', 20002, 'UK');
insert into LeftCustomers values (22, 'FoodPlus', 'Maria Garcia', '789 Pine Rd', 'Madrid', 30003, 'Spain');
insert into LeftCustomers values (89, 'StyleHub', 'James Brown', '321 Elm St', 'Chicago', 60007, 'USA');
insert into LeftCustomers values (42, 'BookWorld', 'Sarah Chen', '654 Maple Dr', 'Toronto', 40004, 'Canada');
insert into LeftCustomers values (64, 'AutoPartsCo', 'Robert Taylor', '987 Birch Ln', 'Berlin', 50005, 'Germany');
insert into LeftCustomers values (77, 'HomeEssentials', 'Lisa Johnson', '147 Cedar St', 'Paris', 70007, 'France');
insert into LeftCustomers values (90, 'SportGear', 'Mike Davis', '258 Spruce Ave', 'Los Angeles', 90001, 'USA');
insert into LeftCustomers values (50, 'OfficeSupply', 'Emma Wilson', '369 Willow Rd', 'Manchester', 80008, 'UK');
insert into LeftCustomers values (101, 'EcoFriendly', 'Tom Harris', '741 Palm Dr', 'Vancouver', 90009, 'Canada');

insert into LeftOrders values (15, 101, 201, '2024-05-20');
insert into LeftOrders values (37, 102, 202, '2024-05-21');
insert into LeftOrders values (22, 103, 203, '2024-05-22');
insert into LeftOrders values (89, 104, 204, '2023-12-01');
insert into LeftOrders values (42, 105, 205, '2024-01-15');
insert into LeftOrders values (64, 106, 206, '2024-03-08');
insert into LeftOrders values (77, 107, 207, '2024-05-23');
insert into LeftOrders values (90, 108, 208, '2022-07-04');
insert into LeftOrders values (50, 109, 209, '2024-03-09');
insert into LeftOrders values (101, 110, 210, '2024-05-24');

select LeftCustomers.CustomerName, LeftOrders.ShipperID
from LeftCustomers left join LeftOrders
on LeftCustomers.CustomerID = LeftOrders.CustomerID;

-- There are also right joins and full outer joins --