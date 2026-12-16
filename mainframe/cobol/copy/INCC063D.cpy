      * ==================================================================
      * COPYBOOK : INCC063D - APAC1CARGO INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCC063D.
           05  INCC-REC-TYPE        PIC X(2).
           05  INCC-INCIDENT-NO           PIC X(12).
           05  INCC-CARGO-REF             PIC X(12).
           05  INCC-APPROVED-FLAG         PIC X.
           05  INCC-CREATED-TS            PIC X(26).
           05  INCC-INSURED-NAME          PIC X(60).
           05  INCC-REMARKS               PIC X(120).
           05  INCC-PORT-OF-DISCHARGE     PIC X(5).
           05  INCC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCC-EFFECTIVE-DATE        PIC 9(8).
           05  INCC-EFFECTIVE-DATE-R REDEFINES INCC-EFFECTIVE-DATE.
               10  INCC-YYYY  PIC 9(4).
               10  INCC-MM    PIC 99.
               10  INCC-DD    PIC 99.
           05  INCC-QUANTITY              PIC S9(9) COMP.
           05  INCC-SETTLEMENT-DATE       PIC 9(8).
           05  INCC-SETTLEMENT-DATE-R REDEFINES INCC-SETTLEMENT-DATE.
               10  INCC-YYYY  PIC 9(4).
               10  INCC-MM    PIC 99.
               10  INCC-DD    PIC 99.
           05  INCC-FILLER          PIC X(17).
