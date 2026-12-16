      * ==================================================================
      * COPYBOOK : REFC081J - GULF1CARGO REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFC081J.
           05  REFC-REC-TYPE        PIC X(2).
           05  REFC-REFERRAL-NO           PIC X(12).
           05  REFC-CARGO-REF             PIC X(10).
           05  REFC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFC-REMARKS               PIC X(120).
           05  REFC-TREATY-REF            PIC X(12).
           05  REFC-EXPIRY-DATE           PIC 9(8).
           05  REFC-EXPIRY-DATE-R REDEFINES REFC-EXPIRY-DATE.
               10  REFC-YYYY  PIC 9(4).
               10  REFC-MM    PIC 99.
               10  REFC-DD    PIC 99.
           05  REFC-CANCELLED-FLAG        PIC X.
           05  REFC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFC-VESSEL-NAME           PIC X(40).
           05  REFC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFC-BROKER-REF            PIC X(14).
           05  REFC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFC-FILLER          PIC X(23).
