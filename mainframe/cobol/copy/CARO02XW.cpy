      * ==================================================================
      * COPYBOOK : CARO02XW - IBERIA OFFSHORE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARO02XW.
           05  CARO-REC-TYPE        PIC X(2).
           05  CARO-CARRIER-NO            PIC X(12).
           05  CARO-OFFSHORE-REF          PIC X(16).
           05  CARO-STATUS-CODE           PIC X(3).
           05  CARO-VESSEL-NAME           PIC X(40).
           05  CARO-COUNTRY-CODE          PIC X(2).
           05  CARO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARO-REMARKS               PIC X(120).
           05  CARO-EXPIRY-DATE           PIC 9(8).
           05  CARO-EXPIRY-DATE-R REDEFINES CARO-EXPIRY-DATE.
               10  CARO-YYYY  PIC 9(4).
               10  CARO-MM    PIC 99.
               10  CARO-DD    PIC 99.
           05  CARO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARO-LIEN-FLAG             PIC X.
           05  CARO-CURRENCY-CODE         PIC X(3).
           05  CARO-CARGO-CLASS           PIC X(4).
           05  CARO-FILLER          PIC X(36).
