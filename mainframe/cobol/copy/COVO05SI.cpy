      * ==================================================================
      * COPYBOOK : COVO05SI - APAC1OFFSHORE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVO05SI.
           05  COVO-REC-TYPE        PIC X(2).
           05  COVO-COVERAGE-NO           PIC X(12).
           05  COVO-OFFSHORE-REF          PIC X(12).
           05  COVO-CREATED-TS            PIC X(26).
           05  COVO-VESSEL-NAME           PIC X(40).
           05  COVO-UPDATED-TS            PIC X(26).
           05  COVO-CONTACT-EMAIL         PIC X(80).
           05  COVO-EFFECTIVE-DATE        PIC 9(8).
           05  COVO-EFFECTIVE-DATE-R REDEFINES COVO-EFFECTIVE-DATE.
               10  COVO-YYYY  PIC 9(4).
               10  COVO-MM    PIC 99.
               10  COVO-DD    PIC 99.
           05  COVO-VOYAGE-REF            PIC X(16).
           05  COVO-APPROVED-FLAG         PIC X.
           05  COVO-PERIL-CODE            PIC X(4).
           05  COVO-CARGO-CLASS           PIC X(4).
           05  COVO-BROKER-REF            PIC X(14).
           05  COVO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVO-STATUS-CODE           PIC X(3).
           05  COVO-FILLER          PIC X(34).
