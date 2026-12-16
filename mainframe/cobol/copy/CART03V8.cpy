      * ==================================================================
      * COPYBOOK : CART03V8 - GULF TRANSIT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CART03V8.
           05  CART-REC-TYPE        PIC X(2).
           05  CART-CARRIER-NO            PIC X(12).
           05  CART-TRANSIT-REF           PIC X(12).
           05  CART-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CART-CONTACT-EMAIL         PIC X(80).
           05  CART-VESSEL-NAME           PIC X(40).
           05  CART-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CART-SURVEYOR-REF          PIC X(12).
           05  CART-CURRENCY-CODE         PIC X(3).
           05  CART-COUNTRY-CODE          PIC X(2).
           05  CART-FILLER          PIC X(36).
