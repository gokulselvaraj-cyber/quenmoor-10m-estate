      * ==================================================================
      * COPYBOOK : ROUL0830 - GULF1LIABILITY ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUL0830.
           05  ROUL-REC-TYPE        PIC X(2).
           05  ROUL-ROUTE-NO              PIC X(12).
           05  ROUL-LIABILITY-REF         PIC X(10).
           05  ROUL-BROKER-REF            PIC X(14).
           05  ROUL-EXPIRY-DATE           PIC 9(8).
           05  ROUL-EXPIRY-DATE-R REDEFINES ROUL-EXPIRY-DATE.
               10  ROUL-YYYY  PIC 9(4).
               10  ROUL-MM    PIC 99.
               10  ROUL-DD    PIC 99.
           05  ROUL-INSURED-NAME          PIC X(60).
           05  ROUL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUL-CONTACT-EMAIL         PIC X(80).
           05  ROUL-CARGO-CLASS           PIC X(4).
           05  ROUL-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUL-STATUS-CODE           PIC X(3).
           05  ROUL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUL-FILLER          PIC X(28).
