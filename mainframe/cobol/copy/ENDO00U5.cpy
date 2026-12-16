      * ==================================================================
      * COPYBOOK : ENDO00U5 - EMEA OFFSHORE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDO00U5.
           05  ENDO-REC-TYPE        PIC X(2).
           05  ENDO-ENDORSEMENT-NO        PIC X(12).
           05  ENDO-OFFSHORE-REF          PIC X(16).
           05  ENDO-STATUS-CODE           PIC X(3).
           05  ENDO-CURRENCY-CODE         PIC X(3).
           05  ENDO-EFFECTIVE-DATE        PIC 9(8).
           05  ENDO-EFFECTIVE-DATE-R REDEFINES ENDO-EFFECTIVE-DATE.
               10  ENDO-YYYY  PIC 9(4).
               10  ENDO-MM    PIC 99.
               10  ENDO-DD    PIC 99.
           05  ENDO-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDO-SETTLEMENT-DATE       PIC 9(8).
           05  ENDO-SETTLEMENT-DATE-R REDEFINES ENDO-SETTLEMENT-DATE.
               10  ENDO-YYYY  PIC 9(4).
               10  ENDO-MM    PIC 99.
               10  ENDO-DD    PIC 99.
           05  ENDO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDO-EXPIRY-DATE           PIC 9(8).
           05  ENDO-EXPIRY-DATE-R REDEFINES ENDO-EXPIRY-DATE.
               10  ENDO-YYYY  PIC 9(4).
               10  ENDO-MM    PIC 99.
               10  ENDO-DD    PIC 99.
           05  ENDO-PERIL-CODE            PIC X(4).
           05  ENDO-UPDATED-TS            PIC X(26).
           05  ENDO-REMARKS               PIC X(120).
           05  ENDO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDO-FILLER          PIC X(21).
