      * ==================================================================
      * COPYBOOK : ROUT070O - NORDIC1TRANSIT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUT070O.
           05  ROUT-REC-TYPE        PIC X(2).
           05  ROUT-ROUTE-NO              PIC X(12).
           05  ROUT-TRANSIT-REF           PIC X(10).
           05  ROUT-COUNTRY-CODE          PIC X(2).
           05  ROUT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUT-STATUS-CODE           PIC X(3).
           05  ROUT-EFFECTIVE-DATE        PIC 9(8).
           05  ROUT-EFFECTIVE-DATE-R REDEFINES ROUT-EFFECTIVE-DATE.
               10  ROUT-YYYY  PIC 9(4).
               10  ROUT-MM    PIC 99.
               10  ROUT-DD    PIC 99.
           05  ROUT-CREATED-BY            PIC X(12).
           05  ROUT-INSURED-NAME          PIC X(60).
           05  ROUT-UPDATED-TS            PIC X(26).
           05  ROUT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUT-FILLER          PIC X(16).
