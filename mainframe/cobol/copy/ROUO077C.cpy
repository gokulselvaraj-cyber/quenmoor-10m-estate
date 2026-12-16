      * ==================================================================
      * COPYBOOK : ROUO077C - NORDIC1OFFSHORE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUO077C.
           05  ROUO-REC-TYPE        PIC X(2).
           05  ROUO-ROUTE-NO              PIC X(12).
           05  ROUO-OFFSHORE-REF          PIC X(10).
           05  ROUO-CONTACT-EMAIL         PIC X(80).
           05  ROUO-CURRENCY-CODE         PIC X(3).
           05  ROUO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUO-CREATED-BY            PIC X(12).
           05  ROUO-INSURED-NAME          PIC X(60).
           05  ROUO-REMARKS               PIC X(120).
           05  ROUO-PORT-OF-LOADING       PIC X(5).
           05  ROUO-PERIL-CODE            PIC X(4).
           05  ROUO-LINE-COUNT            PIC S9(9) COMP.
           05  ROUO-SETTLEMENT-DATE       PIC 9(8).
           05  ROUO-SETTLEMENT-DATE-R REDEFINES ROUO-SETTLEMENT-DATE.
               10  ROUO-YYYY  PIC 9(4).
               10  ROUO-MM    PIC 99.
               10  ROUO-DD    PIC 99.
           05  ROUO-EFFECTIVE-DATE        PIC 9(8).
           05  ROUO-EFFECTIVE-DATE-R REDEFINES ROUO-EFFECTIVE-DATE.
               10  ROUO-YYYY  PIC 9(4).
               10  ROUO-MM    PIC 99.
               10  ROUO-DD    PIC 99.
           05  ROUO-CARGO-CLASS           PIC X(4).
           05  ROUO-FILLER          PIC X(16).
