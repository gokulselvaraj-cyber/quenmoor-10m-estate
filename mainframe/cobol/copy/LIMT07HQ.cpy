      * ==================================================================
      * COPYBOOK : LIMT07HQ - IBERIA1TRANSIT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMT07HQ.
           05  LIMT-REC-TYPE        PIC X(2).
           05  LIMT-LIMIT-NO              PIC X(12).
           05  LIMT-TRANSIT-REF           PIC X(12).
           05  LIMT-CREATED-BY            PIC X(12).
           05  LIMT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMT-SETTLEMENT-DATE       PIC 9(8).
           05  LIMT-SETTLEMENT-DATE-R REDEFINES LIMT-SETTLEMENT-DATE.
               10  LIMT-YYYY  PIC 9(4).
               10  LIMT-MM    PIC 99.
               10  LIMT-DD    PIC 99.
           05  LIMT-EFFECTIVE-DATE        PIC 9(8).
           05  LIMT-EFFECTIVE-DATE-R REDEFINES LIMT-EFFECTIVE-DATE.
               10  LIMT-YYYY  PIC 9(4).
               10  LIMT-MM    PIC 99.
               10  LIMT-DD    PIC 99.
           05  LIMT-CARGO-CLASS           PIC X(4).
           05  LIMT-PRIORITY              PIC S9(9) COMP.
           05  LIMT-PERIL-CODE            PIC X(4).
           05  LIMT-QUANTITY              PIC S9(9) COMP.
           05  LIMT-FILLER          PIC X(30).
