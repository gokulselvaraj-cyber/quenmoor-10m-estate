      * ==================================================================
      * COPYBOOK : EXCC05JP - EMEA1CARGO EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC05JP.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCLUSION-NO          PIC X(12).
           05  EXCC-CARGO-REF             PIC X(16).
           05  EXCC-CANCELLED-FLAG        PIC X.
           05  EXCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCC-VESSEL-NAME           PIC X(40).
           05  EXCC-VOYAGE-REF            PIC X(16).
           05  EXCC-SETTLEMENT-DATE       PIC 9(8).
           05  EXCC-SETTLEMENT-DATE-R REDEFINES EXCC-SETTLEMENT-DATE.
               10  EXCC-YYYY  PIC 9(4).
               10  EXCC-MM    PIC 99.
               10  EXCC-DD    PIC 99.
           05  EXCC-INSURED-NAME          PIC X(60).
           05  EXCC-CREATED-TS            PIC X(26).
           05  EXCC-CARGO-CLASS           PIC X(4).
           05  EXCC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCC-REMARKS               PIC X(120).
           05  EXCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCC-FILLER          PIC X(29).
