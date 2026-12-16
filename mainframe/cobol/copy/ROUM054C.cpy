      * ==================================================================
      * COPYBOOK : ROUM054C - EMEA1MARINE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUM054C.
           05  ROUM-REC-TYPE        PIC X(2).
           05  ROUM-ROUTE-NO              PIC X(12).
           05  ROUM-MARINE-REF            PIC X(10).
           05  ROUM-UPDATED-TS            PIC X(26).
           05  ROUM-CANCELLED-FLAG        PIC X.
           05  ROUM-CREATED-TS            PIC X(26).
           05  ROUM-CREATED-BY            PIC X(12).
           05  ROUM-EXPIRY-DATE           PIC 9(8).
           05  ROUM-EXPIRY-DATE-R REDEFINES ROUM-EXPIRY-DATE.
               10  ROUM-YYYY  PIC 9(4).
               10  ROUM-MM    PIC 99.
               10  ROUM-DD    PIC 99.
           05  ROUM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUM-EFFECTIVE-DATE        PIC 9(8).
           05  ROUM-EFFECTIVE-DATE-R REDEFINES ROUM-EFFECTIVE-DATE.
               10  ROUM-YYYY  PIC 9(4).
               10  ROUM-MM    PIC 99.
               10  ROUM-DD    PIC 99.
           05  ROUM-FILLER          PIC X(28).
