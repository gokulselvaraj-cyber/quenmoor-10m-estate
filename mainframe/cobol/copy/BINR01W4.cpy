      * ==================================================================
      * COPYBOOK : BINR01W4 - AMER REINSURANCE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINR01W4.
           05  BINR-REC-TYPE        PIC X(2).
           05  BINR-BINDER-NO             PIC X(12).
           05  BINR-REINSURANCE-REF       PIC X(12).
           05  BINR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINR-STATUS-CODE           PIC X(3).
           05  BINR-CREATED-TS            PIC X(26).
           05  BINR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINR-INSURED-NAME          PIC X(60).
           05  BINR-SURVEYOR-REF          PIC X(12).
           05  BINR-LINE-COUNT            PIC S9(9) COMP.
           05  BINR-REMARKS               PIC X(120).
           05  BINR-SETTLEMENT-DATE       PIC 9(8).
           05  BINR-SETTLEMENT-DATE-R REDEFINES BINR-SETTLEMENT-DATE.
               10  BINR-YYYY  PIC 9(4).
               10  BINR-MM    PIC 99.
               10  BINR-DD    PIC 99.
           05  BINR-FILLER          PIC X(20).
