      * ==================================================================
      * COPYBOOK : CART05J8 - EMEA1TRANSIT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CART05J8.
           05  CART-REC-TYPE        PIC X(2).
           05  CART-CARRIER-NO            PIC X(12).
           05  CART-TRANSIT-REF           PIC X(12).
           05  CART-PORT-OF-DISCHARGE     PIC X(5).
           05  CART-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CART-PORT-OF-LOADING       PIC X(5).
           05  CART-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CART-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CART-LINE-COUNT            PIC S9(9) COMP.
           05  CART-TREATY-REF            PIC X(12).
           05  CART-COUNTRY-CODE          PIC X(2).
           05  CART-LIEN-FLAG             PIC X.
           05  CART-FILLER          PIC X(36).
