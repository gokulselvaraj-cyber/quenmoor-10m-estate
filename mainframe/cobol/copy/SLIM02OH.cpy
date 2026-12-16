      * ==================================================================
      * COPYBOOK : SLIM02OH - NORDIC MARINE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIM02OH.
           05  SLIM-REC-TYPE        PIC X(2).
           05  SLIM-SLIP-NO               PIC X(12).
           05  SLIM-MARINE-REF            PIC X(12).
           05  SLIM-REMARKS               PIC X(120).
           05  SLIM-EXPIRY-DATE           PIC 9(8).
           05  SLIM-EXPIRY-DATE-R REDEFINES SLIM-EXPIRY-DATE.
               10  SLIM-YYYY  PIC 9(4).
               10  SLIM-MM    PIC 99.
               10  SLIM-DD    PIC 99.
           05  SLIM-COUNTRY-CODE          PIC X(2).
           05  SLIM-VOYAGE-REF            PIC X(16).
           05  SLIM-EFFECTIVE-DATE        PIC 9(8).
           05  SLIM-EFFECTIVE-DATE-R REDEFINES SLIM-EFFECTIVE-DATE.
               10  SLIM-YYYY  PIC 9(4).
               10  SLIM-MM    PIC 99.
               10  SLIM-DD    PIC 99.
           05  SLIM-PRIORITY              PIC S9(9) COMP.
           05  SLIM-SETTLEMENT-DATE       PIC 9(8).
           05  SLIM-SETTLEMENT-DATE-R REDEFINES SLIM-SETTLEMENT-DATE.
               10  SLIM-YYYY  PIC 9(4).
               10  SLIM-MM    PIC 99.
               10  SLIM-DD    PIC 99.
           05  SLIM-STATUS-CODE           PIC X(3).
           05  SLIM-CANCELLED-FLAG        PIC X.
           05  SLIM-APPROVED-FLAG         PIC X.
           05  SLIM-CREATED-TS            PIC X(26).
           05  SLIM-BROKER-REF            PIC X(14).
           05  SLIM-FILLER          PIC X(33).
