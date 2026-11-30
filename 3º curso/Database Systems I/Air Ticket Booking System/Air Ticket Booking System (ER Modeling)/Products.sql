-- Create the table --
create table Products (ProductID int, ProductName varchar(20), SupplierID int, CategoryID int, Unit varchar(20), Price float)

-- Insert the records in the table --
insert into Products values (1001, 'Tomatoes', 101, 2, '20 000 units', 3.32)
insert into Products values (1002, 'Cabbage', 102, 1, '10 000 units', 4.56)
insert into Products values (1003, 'Carrots', 103, 2, '3 000 units', 5.78)
insert into Products values (1004, 'Potatoes', 103, 4, '6 000 units', 1.34)
insert into Products values (1005, 'Corn', 101, 4, '7 000 units', 4.92)
insert into Products values (1006, 'Lettuce', 102, 1, '30 000 units', 7.83)
insert into Products values (1007, 'Apples', 104, 2, '15 000 units', 2.74)
insert into Products values (1008, 'Bananas', 104, 3, '3 000 units', 2.19)
insert into Products values (1009, 'Kiwi', 102, 4, '2 000 units', 5.83)
insert into Products values (1010, 'Pear', 103, 1, '1 000 units', 1.12)
insert into Products values (1011, 'Watermelon', 101, 2, '4 000 units', 4.87)

-- Show in ascendent order --
select * from Products order by ProductID
select * from Products order by ProductName
select * from Products order by SupplierID
select * from Products order by CategoryID
select * from Products order by Unit
select * from Products order by Price

-- Show in descendent order --
select * from Products order by ProductID desc
select * from Products order by ProductName desc
select * from Products order by SupplierID desc
select * from Products order by CategoryID desc
select * from Products order by Unit desc
select * from Products order by Price desc

-- Show one particular record --
select * from Products where ProductID=1001

-- Change a value --
update Products
set Unit = '14 000 units' where ProductID = 1004
select * from Products where ProductID = 1004

-- Delete a record --
delete from Products where ProductID = 1001
select * from Products

-- Show minimum and maximum --
select min(Price) from Products
select max(Price) from Products

-- Show numer of records --
select count (*) from Products

-- Show sum and average of a column --
select sum(price) from Products
select avg(price) from Products

-- Show the records inside of a range
select * from Products where Price between 3 and 5

-- Use an alias --
select Price as Money from Products;