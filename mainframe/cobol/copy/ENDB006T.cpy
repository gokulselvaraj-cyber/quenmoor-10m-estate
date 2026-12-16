      * ==================================================================
      * COPYBOOK : ENDB006T - BROKER ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDB006T.
           05  ENDB-REC-TYPE        PIC X(2).
           05  ENDB-ENDORSEMENT-NO        PIC X(12).
           05  ENDB-BROKER-REF            PIC X(10).
           05  ENDB-EFFECTIVE-DATE        PIC 9(8).
           05  ENDB-EFFECTIVE-DATE-R REDEFINES ENDB-EFFECTIVE-DATE.
               10  ENDB-YYYY  PIC 9(4).
               10  ENDB-MM    PIC 99.
               10  ENDB-DD    PIC 99.
           05  ENDB-CURRENCY-CODE         PIC X(3).
           05  ENDB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDB-CREATED-TS            PIC X(26).
           05  ENDB-UPDATED-TS            PIC X(26).
           05  ENDB-QUANTITY              PIC S9(9) COMP.
           05  ENDB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDB-PORT-OF-LOADING       PIC X(5).
           05  ENDB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDB-CREATED-BY            PIC X(12).
           05  ENDB-FILLER          PIC X(21).
