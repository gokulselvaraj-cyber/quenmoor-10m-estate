      * ==================================================================
      * COPYBOOK : CART07R8 - IBERIA1TRANSIT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CART07R8.
           05  CART-REC-TYPE        PIC X(2).
           05  CART-CARRIER-NO            PIC X(12).
           05  CART-TRANSIT-REF           PIC X(10).
           05  CART-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CART-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CART-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CART-BROKER-REF            PIC X(14).
           05  CART-PORT-OF-LOADING       PIC X(5).
           05  CART-STATUS-CODE           PIC X(3).
           05  CART-SETTLEMENT-DATE       PIC 9(8).
           05  CART-SETTLEMENT-DATE-R REDEFINES CART-SETTLEMENT-DATE.
               10  CART-YYYY  PIC 9(4).
               10  CART-MM    PIC 99.
               10  CART-DD    PIC 99.
           05  CART-FILLER          PIC X(36).
