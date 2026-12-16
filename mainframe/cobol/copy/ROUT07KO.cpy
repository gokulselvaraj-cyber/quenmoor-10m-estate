      * ==================================================================
      * COPYBOOK : ROUT07KO - IBERIA1TRANSIT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUT07KO.
           05  ROUT-REC-TYPE        PIC X(2).
           05  ROUT-ROUTE-NO              PIC X(12).
           05  ROUT-TRANSIT-REF           PIC X(10).
           05  ROUT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUT-CARGO-CLASS           PIC X(4).
           05  ROUT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUT-EFFECTIVE-DATE        PIC 9(8).
           05  ROUT-EFFECTIVE-DATE-R REDEFINES ROUT-EFFECTIVE-DATE.
               10  ROUT-YYYY  PIC 9(4).
               10  ROUT-MM    PIC 99.
               10  ROUT-DD    PIC 99.
           05  ROUT-APPROVED-FLAG         PIC X.
           05  ROUT-CREATED-TS            PIC X(26).
           05  ROUT-LINE-COUNT            PIC S9(9) COMP.
           05  ROUT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUT-CANCELLED-FLAG        PIC X.
           05  ROUT-CONTACT-EMAIL         PIC X(80).
           05  ROUT-FILLER          PIC X(16).
