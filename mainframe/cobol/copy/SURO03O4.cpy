      * ==================================================================
      * COPYBOOK : SURO03O4 - GULF OFFSHORE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURO03O4.
           05  SURO-REC-TYPE        PIC X(2).
           05  SURO-SURVEYOR-NO           PIC X(12).
           05  SURO-OFFSHORE-REF          PIC X(10).
           05  SURO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURO-COUNTRY-CODE          PIC X(2).
           05  SURO-CREATED-BY            PIC X(12).
           05  SURO-EFFECTIVE-DATE        PIC 9(8).
           05  SURO-EFFECTIVE-DATE-R REDEFINES SURO-EFFECTIVE-DATE.
               10  SURO-YYYY  PIC 9(4).
               10  SURO-MM    PIC 99.
               10  SURO-DD    PIC 99.
           05  SURO-SURVEYOR-REF          PIC X(12).
           05  SURO-CREATED-TS            PIC X(26).
           05  SURO-INSURED-NAME          PIC X(60).
           05  SURO-FILLER          PIC X(20).
