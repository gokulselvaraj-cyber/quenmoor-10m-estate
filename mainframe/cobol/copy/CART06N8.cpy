      * ==================================================================
      * COPYBOOK : CART06N8 - AMER1TRANSIT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CART06N8.
           05  CART-REC-TYPE        PIC X(2).
           05  CART-CARRIER-NO            PIC X(12).
           05  CART-TRANSIT-REF           PIC X(12).
           05  CART-CARGO-CLASS           PIC X(4).
           05  CART-PORT-OF-LOADING       PIC X(5).
           05  CART-LIEN-FLAG             PIC X.
           05  CART-INSURED-NAME          PIC X(60).
           05  CART-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CART-PRIORITY              PIC S9(9) COMP.
           05  CART-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CART-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CART-FILLER          PIC X(36).
