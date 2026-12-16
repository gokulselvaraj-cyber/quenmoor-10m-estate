      * ==================================================================
      * COPYBOOK : HOLT036B - IBERIA TRANSIT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLT036B.
           05  HOLT-REC-TYPE        PIC X(2).
           05  HOLT-HOLD-NO               PIC X(12).
           05  HOLT-TRANSIT-REF           PIC X(10).
           05  HOLT-CONTACT-EMAIL         PIC X(80).
           05  HOLT-EFFECTIVE-DATE        PIC 9(8).
           05  HOLT-EFFECTIVE-DATE-R REDEFINES HOLT-EFFECTIVE-DATE.
               10  HOLT-YYYY  PIC 9(4).
               10  HOLT-MM    PIC 99.
               10  HOLT-DD    PIC 99.
           05  HOLT-INSURED-NAME          PIC X(60).
           05  HOLT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLT-PERIL-CODE            PIC X(4).
           05  HOLT-SETTLEMENT-DATE       PIC 9(8).
           05  HOLT-SETTLEMENT-DATE-R REDEFINES HOLT-SETTLEMENT-DATE.
               10  HOLT-YYYY  PIC 9(4).
               10  HOLT-MM    PIC 99.
               10  HOLT-DD    PIC 99.
           05  HOLT-CREATED-BY            PIC X(12).
           05  HOLT-CARGO-CLASS           PIC X(4).
           05  HOLT-FILLER          PIC X(27).
