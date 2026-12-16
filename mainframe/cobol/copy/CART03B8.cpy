      * ==================================================================
      * COPYBOOK : CART03B8 - IBERIA TRANSIT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CART03B8.
           05  CART-REC-TYPE        PIC X(2).
           05  CART-CARRIER-NO            PIC X(12).
           05  CART-TRANSIT-REF           PIC X(16).
           05  CART-STATUS-CODE           PIC X(3).
           05  CART-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CART-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CART-BROKER-REF            PIC X(14).
           05  CART-VESSEL-NAME           PIC X(40).
           05  CART-SETTLEMENT-DATE       PIC 9(8).
           05  CART-SETTLEMENT-DATE-R REDEFINES CART-SETTLEMENT-DATE.
               10  CART-YYYY  PIC 9(4).
               10  CART-MM    PIC 99.
               10  CART-DD    PIC 99.
           05  CART-PERIL-CODE            PIC X(4).
           05  CART-FILLER          PIC X(36).
