      * ==================================================================
      * COPYBOOK : ROUT034O - IBERIA TRANSIT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUT034O.
           05  ROUT-REC-TYPE        PIC X(2).
           05  ROUT-ROUTE-NO              PIC X(12).
           05  ROUT-TRANSIT-REF           PIC X(10).
           05  ROUT-EXPIRY-DATE           PIC 9(8).
           05  ROUT-EXPIRY-DATE-R REDEFINES ROUT-EXPIRY-DATE.
               10  ROUT-YYYY  PIC 9(4).
               10  ROUT-MM    PIC 99.
               10  ROUT-DD    PIC 99.
           05  ROUT-CREATED-BY            PIC X(12).
           05  ROUT-EFFECTIVE-DATE        PIC 9(8).
           05  ROUT-EFFECTIVE-DATE-R REDEFINES ROUT-EFFECTIVE-DATE.
               10  ROUT-YYYY  PIC 9(4).
               10  ROUT-MM    PIC 99.
               10  ROUT-DD    PIC 99.
           05  ROUT-TREATY-REF            PIC X(12).
           05  ROUT-LINE-COUNT            PIC S9(9) COMP.
           05  ROUT-SURVEYOR-REF          PIC X(12).
           05  ROUT-UPDATED-TS            PIC X(26).
           05  ROUT-FILLER          PIC X(16).
