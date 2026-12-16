      * ==================================================================
      * COPYBOOK : CESO01C7 - APAC OFFSHORE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESO01C7.
           05  CESO-REC-TYPE        PIC X(2).
           05  CESO-CESSION-NO            PIC X(12).
           05  CESO-OFFSHORE-REF          PIC X(10).
           05  CESO-CREATED-TS            PIC X(26).
           05  CESO-CREATED-BY            PIC X(12).
           05  CESO-QUANTITY              PIC S9(9) COMP.
           05  CESO-VESSEL-NAME           PIC X(40).
           05  CESO-CANCELLED-FLAG        PIC X.
           05  CESO-REMARKS               PIC X(120).
           05  CESO-INSURED-NAME          PIC X(60).
           05  CESO-EFFECTIVE-DATE        PIC 9(8).
           05  CESO-EFFECTIVE-DATE-R REDEFINES CESO-EFFECTIVE-DATE.
               10  CESO-YYYY  PIC 9(4).
               10  CESO-MM    PIC 99.
               10  CESO-DD    PIC 99.
           05  CESO-FILLER          PIC X(23).
