# Point of Sale System — C++

A terminal-based Point of Sale (POS) system built in C++ as a first-semester programming project.

## Features

- View a catalog of 10 products across Drinks, Food, and Snacks
- Add items to cart by product ID and quantity
- Remove items fully or reduce quantity
- View cart with per-item line totals
- Checkout with subtotal, 8% tax, and grand total
- Receipt printout that clears the cart automatically
- Input validation throughout

## Concepts Used

- Structs (`Product`, `CartItem`)
- Fixed-size arrays
- Functions and pass-by-reference
- `switch` / `if-else` control flow
- `cin` / `cout` with input validation
- `iomanip` for formatted output

## How to Compile

### Using Dev-C++
1. Open `pos.cpp` in Dev-C++
2. Press **F9** to compile and run

### Using g++ (MinGW)
```bash
g++ -o pos.exe pos.cpp
pos.exe
```

## Menu Options

```
1. View Products
2. Add Item to Cart
3. Remove Item from Cart
4. View Cart
5. Checkout & Print Receipt
6. Exit
```

## Sample Receipt

```
**************************************************
              POINT OF SALE - RECEIPT
**************************************************
Cola                  2 x $1.50  =  $3.00
Burger                1 x $6.99  =  $6.99
--------------------------------------------------
                          Subtotal: $9.99
                          Tax (8%): $0.80
--------------------------------------------------
                          TOTAL:    $10.79
**************************************************
               Thank you for your purchase!
**************************************************
```

## Project Info

- **Language:** C++
- **Standard:** C++98 compatible
- **Semester:** 1st Semester
- **IDE:** Dev-C++ (TDM-GCC 4.9.2)
