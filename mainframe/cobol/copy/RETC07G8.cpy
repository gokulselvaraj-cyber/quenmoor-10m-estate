      * ==================================================================
      * COPYBOOK : RETC07G8 - IBERIA1CARGO RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETC07G8.
           05  RETC-REC-TYPE        PIC X(2).
           05  RETC-RETROCESSION-NO       PIC X(12).
           05  RETC-CARGO-REF             PIC X(12).
           05  RETC-CANCELLED-FLAG        PIC X.
           05  RETC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETC-COUNTRY-CODE          PIC X(2).
           05  RETC-STATUS-CODE           PIC X(3).
           05  RETC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETC-VOYAGE-REF            PIC X(16).
           05  RETC-SETTLEMENT-DATE       PIC 9(8).
           05  RETC-SETTLEMENT-DATE-R REDEFINES RETC-SETTLEMENT-DATE.
               10  RETC-YYYY  PIC 9(4).
               10  RETC-MM    PIC 99.
               10  RETC-DD    PIC 99.
           05  RETC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETC-UPDATED-TS            PIC X(26).
           05  RETC-LINE-COUNT            PIC S9(9) COMP.
           05  RETC-REMARKS               PIC X(120).
           05  RETC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETC-FILLER          PIC X(24).
