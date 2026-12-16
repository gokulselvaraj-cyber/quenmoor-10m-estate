      * ==================================================================
      * COPYBOOK : ACCT088A - GULF1TRANSIT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCT088A.
           05  ACCT-REC-TYPE        PIC X(2).
           05  ACCT-ACCUMULATION-NO       PIC X(12).
           05  ACCT-TRANSIT-REF           PIC X(16).
           05  ACCT-CREATED-BY            PIC X(12).
           05  ACCT-LINE-COUNT            PIC S9(9) COMP.
           05  ACCT-UPDATED-TS            PIC X(26).
           05  ACCT-CREATED-TS            PIC X(26).
           05  ACCT-CANCELLED-FLAG        PIC X.
           05  ACCT-EXPIRY-DATE           PIC 9(8).
           05  ACCT-EXPIRY-DATE-R REDEFINES ACCT-EXPIRY-DATE.
               10  ACCT-YYYY  PIC 9(4).
               10  ACCT-MM    PIC 99.
               10  ACCT-DD    PIC 99.
           05  ACCT-PERIL-CODE            PIC X(4).
           05  ACCT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCT-INSURED-NAME          PIC X(60).
           05  ACCT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCT-VOYAGE-REF            PIC X(16).
           05  ACCT-FILLER          PIC X(26).
