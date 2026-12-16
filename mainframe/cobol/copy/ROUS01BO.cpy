      * ==================================================================
      * COPYBOOK : ROUS01BO - APAC STORAGE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUS01BO.
           05  ROUS-REC-TYPE        PIC X(2).
           05  ROUS-ROUTE-NO              PIC X(12).
           05  ROUS-STORAGE-REF           PIC X(12).
           05  ROUS-CANCELLED-FLAG        PIC X.
           05  ROUS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUS-VESSEL-NAME           PIC X(40).
           05  ROUS-CREATED-BY            PIC X(12).
           05  ROUS-CURRENCY-CODE         PIC X(3).
           05  ROUS-SETTLEMENT-DATE       PIC 9(8).
           05  ROUS-SETTLEMENT-DATE-R REDEFINES ROUS-SETTLEMENT-DATE.
               10  ROUS-YYYY  PIC 9(4).
               10  ROUS-MM    PIC 99.
               10  ROUS-DD    PIC 99.
           05  ROUS-CREATED-TS            PIC X(26).
           05  ROUS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUS-COUNTRY-CODE          PIC X(2).
           05  ROUS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUS-FILLER          PIC X(28).
