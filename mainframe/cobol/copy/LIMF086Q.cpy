      * ==================================================================
      * COPYBOOK : LIMF086Q - GULF1FLEET LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMF086Q.
           05  LIMF-REC-TYPE        PIC X(2).
           05  LIMF-LIMIT-NO              PIC X(12).
           05  LIMF-FLEET-REF             PIC X(12).
           05  LIMF-APPROVED-FLAG         PIC X.
           05  LIMF-LINE-COUNT            PIC S9(9) COMP.
           05  LIMF-CURRENCY-CODE         PIC X(3).
           05  LIMF-CARGO-CLASS           PIC X(4).
           05  LIMF-CREATED-TS            PIC X(26).
           05  LIMF-VOYAGE-REF            PIC X(16).
           05  LIMF-COUNTRY-CODE          PIC X(2).
           05  LIMF-SETTLEMENT-DATE       PIC 9(8).
           05  LIMF-SETTLEMENT-DATE-R REDEFINES LIMF-SETTLEMENT-DATE.
               10  LIMF-YYYY  PIC 9(4).
               10  LIMF-MM    PIC 99.
               10  LIMF-DD    PIC 99.
           05  LIMF-INSURED-NAME          PIC X(60).
           05  LIMF-FILLER          PIC X(18).
