      * ==================================================================
      * COPYBOOK : DEPT05HL - EMEA1TRANSIT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPT05HL.
           05  DEPT-REC-TYPE        PIC X(2).
           05  DEPT-DEPOT-NO              PIC X(12).
           05  DEPT-TRANSIT-REF           PIC X(12).
           05  DEPT-SETTLEMENT-DATE       PIC 9(8).
           05  DEPT-SETTLEMENT-DATE-R REDEFINES DEPT-SETTLEMENT-DATE.
               10  DEPT-YYYY  PIC 9(4).
               10  DEPT-MM    PIC 99.
               10  DEPT-DD    PIC 99.
           05  DEPT-REMARKS               PIC X(120).
           05  DEPT-CREATED-BY            PIC X(12).
           05  DEPT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPT-CURRENCY-CODE         PIC X(3).
           05  DEPT-APPROVED-FLAG         PIC X.
           05  DEPT-CARGO-CLASS           PIC X(4).
           05  DEPT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPT-FILLER          PIC X(25).
