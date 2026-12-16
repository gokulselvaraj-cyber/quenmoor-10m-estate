      * ==================================================================
      * COPYBOOK : VEST046D - BALTIC TRANSIT VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VEST046D.
           05  VEST-REC-TYPE        PIC X(2).
           05  VEST-VESSEL-NO             PIC X(12).
           05  VEST-TRANSIT-REF           PIC X(12).
           05  VEST-EFFECTIVE-DATE        PIC 9(8).
           05  VEST-EFFECTIVE-DATE-R REDEFINES VEST-EFFECTIVE-DATE.
               10  VEST-YYYY  PIC 9(4).
               10  VEST-MM    PIC 99.
               10  VEST-DD    PIC 99.
           05  VEST-INSURED-NAME          PIC X(60).
           05  VEST-COUNTRY-CODE          PIC X(2).
           05  VEST-CARGO-CLASS           PIC X(4).
           05  VEST-CREATED-BY            PIC X(12).
           05  VEST-CURRENCY-CODE         PIC X(3).
           05  VEST-QUANTITY              PIC S9(9) COMP.
           05  VEST-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VEST-CREATED-TS            PIC X(26).
           05  VEST-FILLER          PIC X(29).
