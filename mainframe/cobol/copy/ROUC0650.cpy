      * ==================================================================
      * COPYBOOK : ROUC0650 - AMER1CARGO ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUC0650.
           05  ROUC-REC-TYPE        PIC X(2).
           05  ROUC-ROUTE-NO              PIC X(12).
           05  ROUC-CARGO-REF             PIC X(10).
           05  ROUC-CANCELLED-FLAG        PIC X.
           05  ROUC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUC-CURRENCY-CODE         PIC X(3).
           05  ROUC-STATUS-CODE           PIC X(3).
           05  ROUC-SETTLEMENT-DATE       PIC 9(8).
           05  ROUC-SETTLEMENT-DATE-R REDEFINES ROUC-SETTLEMENT-DATE.
               10  ROUC-YYYY  PIC 9(4).
               10  ROUC-MM    PIC 99.
               10  ROUC-DD    PIC 99.
           05  ROUC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUC-LINE-COUNT            PIC S9(9) COMP.
           05  ROUC-CARGO-CLASS           PIC X(4).
           05  ROUC-CREATED-TS            PIC X(26).
           05  ROUC-EXPIRY-DATE           PIC 9(8).
           05  ROUC-EXPIRY-DATE-R REDEFINES ROUC-EXPIRY-DATE.
               10  ROUC-YYYY  PIC 9(4).
               10  ROUC-MM    PIC 99.
               10  ROUC-DD    PIC 99.
           05  ROUC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUC-FILLER          PIC X(28).
