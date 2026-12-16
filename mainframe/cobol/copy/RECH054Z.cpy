      * ==================================================================
      * COPYBOOK : RECH054Z - EMEA1HULL RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH054Z.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECONCILIATION-NO     PIC X(12).
           05  RECH-HULL-REF              PIC X(12).
           05  RECH-CREATED-BY            PIC X(12).
           05  RECH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECH-SETTLEMENT-DATE       PIC 9(8).
           05  RECH-SETTLEMENT-DATE-R REDEFINES RECH-SETTLEMENT-DATE.
               10  RECH-YYYY  PIC 9(4).
               10  RECH-MM    PIC 99.
               10  RECH-DD    PIC 99.
           05  RECH-EXPIRY-DATE           PIC 9(8).
           05  RECH-EXPIRY-DATE-R REDEFINES RECH-EXPIRY-DATE.
               10  RECH-YYYY  PIC 9(4).
               10  RECH-MM    PIC 99.
               10  RECH-DD    PIC 99.
           05  RECH-INSURED-NAME          PIC X(60).
           05  RECH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECH-SURVEYOR-REF          PIC X(12).
           05  RECH-CANCELLED-FLAG        PIC X.
           05  RECH-EFFECTIVE-DATE        PIC 9(8).
           05  RECH-EFFECTIVE-DATE-R REDEFINES RECH-EFFECTIVE-DATE.
               10  RECH-YYYY  PIC 9(4).
               10  RECH-MM    PIC 99.
               10  RECH-DD    PIC 99.
           05  RECH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECH-CARGO-CLASS           PIC X(4).
           05  RECH-LINE-COUNT            PIC S9(9) COMP.
           05  RECH-FILLER          PIC X(27).
