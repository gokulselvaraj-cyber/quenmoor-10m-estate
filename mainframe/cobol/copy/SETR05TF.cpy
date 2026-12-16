      * ==================================================================
      * COPYBOOK : SETR05TF - APAC1REINSURANCE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETR05TF.
           05  SETR-REC-TYPE        PIC X(2).
           05  SETR-SETTLEMENT-NO         PIC X(12).
           05  SETR-REINSURANCE-REF       PIC X(12).
           05  SETR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETR-APPROVED-FLAG         PIC X.
           05  SETR-VESSEL-NAME           PIC X(40).
           05  SETR-INSURED-NAME          PIC X(60).
           05  SETR-PRIORITY              PIC S9(9) COMP.
           05  SETR-EFFECTIVE-DATE        PIC 9(8).
           05  SETR-EFFECTIVE-DATE-R REDEFINES SETR-EFFECTIVE-DATE.
               10  SETR-YYYY  PIC 9(4).
               10  SETR-MM    PIC 99.
               10  SETR-DD    PIC 99.
           05  SETR-CREATED-TS            PIC X(26).
           05  SETR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETR-LINE-COUNT            PIC S9(9) COMP.
           05  SETR-FILLER          PIC X(19).
