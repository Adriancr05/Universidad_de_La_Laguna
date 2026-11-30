# filename: main.py
from fastapi import FastAPI, HTTPException
from pydantic import BaseModel

app = FastAPI()

# --- Data model ---
class Item(BaseModel):
    id: int
    name: str
    description: str | None = None

# --- In-memory database ---
items_db = {}

# --- Create ---
@app.post("/items/", response_model=Item)
def create_item(item: Item):
    if item.id in items_db:
        raise HTTPException(status_code=400, detail="Item already exists")
    items_db[item.id] = item
    return item

# --- Read (all items) ---
@app.get("/items/", response_model=list[Item])
def read_items():
    return list(items_db.values())

# --- Read (single item) ---
@app.get("/items/{item_id}", response_model=Item)
def read_item(item_id: int):
    if item_id not in items_db:
        raise HTTPException(status_code=404, detail="Item not found")
    return items_db[item_id]

# --- Update ---
@app.put("/items/{item_id}", response_model=Item)
def update_item(item_id: int, updated_item: Item):
    if item_id not in items_db:
        raise HTTPException(status_code=404, detail="Item not found")
    items_db[item_id] = updated_item
    return updated_item

# --- Delete ---
@app.delete("/items/{item_id}")
def delete_item(item_id: int):
    if item_id not in items_db:
        raise HTTPException(status_code=404, detail="Item not found")
    del items_db[item_id]
    return {"message": "Item deleted successfully"}
