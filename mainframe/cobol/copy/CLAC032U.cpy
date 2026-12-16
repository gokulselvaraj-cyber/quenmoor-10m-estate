      * ==================================================================
      * COPYBOOK : CLAC032U - IBERIA CARGO CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC032U.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAUSE-NO             PIC X(12).
           05  CLAC-CARGO-REF             PIC X(16).
           05  CLAC-CARGO-CLASS           PIC X(4).
           05  CLAC-CONTACT-EMAIL         PIC X(80).
           05  CLAC-SETTLEMENT-DATE       PIC 9(8).
           05  CLAC-SETTLEMENT-DATE-R REDEFINES CLAC-SETTLEMENT-DATE.
               10  CLAC-YYYY  PIC 9(4).
               10  CLAC-MM    PIC 99.
               10  CLAC-DD    PIC 99.
           05  CLAC-APPROVED-FLAG         PIC X.
           05  CLAC-STATUS-CODE           PIC X(3).
           05  CLAC-UPDATED-TS            PIC X(26).
           05  CLAC-COUNTRY-CODE          PIC X(2).
           05  CLAC-REMARKS               PIC X(120).
           05  CLAC-CURRENCY-CODE         PIC X(3).
           05  CLAC-FILLER          PIC X(22).
