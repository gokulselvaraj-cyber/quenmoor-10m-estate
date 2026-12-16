      * ==================================================================
      * COPYBOOK : CART02R8 - NORDIC TRANSIT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CART02R8.
           05  CART-REC-TYPE        PIC X(2).
           05  CART-CARRIER-NO            PIC X(12).
           05  CART-TRANSIT-REF           PIC X(10).
           05  CART-CARGO-CLASS           PIC X(4).
           05  CART-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CART-PERIL-CODE            PIC X(4).
           05  CART-UPDATED-TS            PIC X(26).
           05  CART-COUNTRY-CODE          PIC X(2).
           05  CART-INSURED-NAME          PIC X(60).
           05  CART-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CART-STATUS-CODE           PIC X(3).
           05  CART-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CART-REMARKS               PIC X(120).
           05  CART-FILLER          PIC X(36).
