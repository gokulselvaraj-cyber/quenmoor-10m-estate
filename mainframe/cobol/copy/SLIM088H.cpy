      * ==================================================================
      * COPYBOOK : SLIM088H - GULF1MARINE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIM088H.
           05  SLIM-REC-TYPE        PIC X(2).
           05  SLIM-SLIP-NO               PIC X(12).
           05  SLIM-MARINE-REF            PIC X(10).
           05  SLIM-PERIL-CODE            PIC X(4).
           05  SLIM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIM-CREATED-TS            PIC X(26).
           05  SLIM-PORT-OF-LOADING       PIC X(5).
           05  SLIM-EFFECTIVE-DATE        PIC 9(8).
           05  SLIM-EFFECTIVE-DATE-R REDEFINES SLIM-EFFECTIVE-DATE.
               10  SLIM-YYYY  PIC 9(4).
               10  SLIM-MM    PIC 99.
               10  SLIM-DD    PIC 99.
           05  SLIM-SURVEYOR-REF          PIC X(12).
           05  SLIM-BROKER-REF            PIC X(14).
           05  SLIM-QUANTITY              PIC S9(9) COMP.
           05  SLIM-CANCELLED-FLAG        PIC X.
           05  SLIM-UPDATED-TS            PIC X(26).
           05  SLIM-FILLER          PIC X(33).
