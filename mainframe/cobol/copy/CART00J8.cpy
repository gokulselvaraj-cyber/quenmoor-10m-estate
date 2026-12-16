      * ==================================================================
      * COPYBOOK : CART00J8 - TRANSIT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CART00J8.
           05  CART-REC-TYPE        PIC X(2).
           05  CART-CARRIER-NO            PIC X(12).
           05  CART-TRANSIT-REF           PIC X(12).
           05  CART-STATUS-CODE           PIC X(3).
           05  CART-CONTACT-EMAIL         PIC X(80).
           05  CART-PRIORITY              PIC S9(9) COMP.
           05  CART-CREATED-TS            PIC X(26).
           05  CART-INSURED-NAME          PIC X(60).
           05  CART-COUNTRY-CODE          PIC X(2).
           05  CART-SETTLEMENT-DATE       PIC 9(8).
           05  CART-SETTLEMENT-DATE-R REDEFINES CART-SETTLEMENT-DATE.
               10  CART-YYYY  PIC 9(4).
               10  CART-MM    PIC 99.
               10  CART-DD    PIC 99.
           05  CART-VOYAGE-REF            PIC X(16).
           05  CART-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CART-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CART-REMARKS               PIC X(120).
           05  CART-FILLER          PIC X(36).
