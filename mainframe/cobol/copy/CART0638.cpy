      * ==================================================================
      * COPYBOOK : CART0638 - APAC1TRANSIT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CART0638.
           05  CART-REC-TYPE        PIC X(2).
           05  CART-CARRIER-NO            PIC X(12).
           05  CART-TRANSIT-REF           PIC X(12).
           05  CART-CREATED-BY            PIC X(12).
           05  CART-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CART-PERIL-CODE            PIC X(4).
           05  CART-LINE-COUNT            PIC S9(9) COMP.
           05  CART-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CART-CANCELLED-FLAG        PIC X.
           05  CART-INSURED-NAME          PIC X(60).
           05  CART-LIEN-FLAG             PIC X.
           05  CART-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CART-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CART-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CART-FILLER          PIC X(36).
