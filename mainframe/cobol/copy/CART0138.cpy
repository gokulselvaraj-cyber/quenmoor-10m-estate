      * ==================================================================
      * COPYBOOK : CART0138 - EMEA TRANSIT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CART0138.
           05  CART-REC-TYPE        PIC X(2).
           05  CART-CARRIER-NO            PIC X(12).
           05  CART-TRANSIT-REF           PIC X(10).
           05  CART-EFFECTIVE-DATE        PIC 9(8).
           05  CART-EFFECTIVE-DATE-R REDEFINES CART-EFFECTIVE-DATE.
               10  CART-YYYY  PIC 9(4).
               10  CART-MM    PIC 99.
               10  CART-DD    PIC 99.
           05  CART-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CART-EXPIRY-DATE           PIC 9(8).
           05  CART-EXPIRY-DATE-R REDEFINES CART-EXPIRY-DATE.
               10  CART-YYYY  PIC 9(4).
               10  CART-MM    PIC 99.
               10  CART-DD    PIC 99.
           05  CART-LINE-COUNT            PIC S9(9) COMP.
           05  CART-CONTACT-EMAIL         PIC X(80).
           05  CART-TREATY-REF            PIC X(12).
           05  CART-CREATED-TS            PIC X(26).
           05  CART-PERIL-CODE            PIC X(4).
           05  CART-VESSEL-NAME           PIC X(40).
           05  CART-VOYAGE-REF            PIC X(16).
           05  CART-FILLER          PIC X(36).
