      * ==================================================================
      * COPYBOOK : REFC07HJ - IBERIA1CARGO REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFC07HJ.
           05  REFC-REC-TYPE        PIC X(2).
           05  REFC-REFERRAL-NO           PIC X(12).
           05  REFC-CARGO-REF             PIC X(10).
           05  REFC-PORT-OF-DISCHARGE     PIC X(5).
           05  REFC-SURVEYOR-REF          PIC X(12).
           05  REFC-EXPIRY-DATE           PIC 9(8).
           05  REFC-EXPIRY-DATE-R REDEFINES REFC-EXPIRY-DATE.
               10  REFC-YYYY  PIC 9(4).
               10  REFC-MM    PIC 99.
               10  REFC-DD    PIC 99.
           05  REFC-CREATED-TS            PIC X(26).
           05  REFC-QUANTITY              PIC S9(9) COMP.
           05  REFC-REMARKS               PIC X(120).
           05  REFC-CANCELLED-FLAG        PIC X.
           05  REFC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFC-CONTACT-EMAIL         PIC X(80).
           05  REFC-FILLER          PIC X(23).
