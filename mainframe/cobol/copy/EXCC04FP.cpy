      * ==================================================================
      * COPYBOOK : EXCC04FP - BALTIC CARGO EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC04FP.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCLUSION-NO          PIC X(12).
           05  EXCC-CARGO-REF             PIC X(10).
           05  EXCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCC-QUANTITY              PIC S9(9) COMP.
           05  EXCC-INSURED-NAME          PIC X(60).
           05  EXCC-PRIORITY              PIC S9(9) COMP.
           05  EXCC-CREATED-BY            PIC X(12).
           05  EXCC-APPROVED-FLAG         PIC X.
           05  EXCC-UPDATED-TS            PIC X(26).
           05  EXCC-EXPIRY-DATE           PIC 9(8).
           05  EXCC-EXPIRY-DATE-R REDEFINES EXCC-EXPIRY-DATE.
               10  EXCC-YYYY  PIC 9(4).
               10  EXCC-MM    PIC 99.
               10  EXCC-DD    PIC 99.
           05  EXCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCC-FILLER          PIC X(29).
