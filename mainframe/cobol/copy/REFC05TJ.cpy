      * ==================================================================
      * COPYBOOK : REFC05TJ - APAC1CARGO REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFC05TJ.
           05  REFC-REC-TYPE        PIC X(2).
           05  REFC-REFERRAL-NO           PIC X(12).
           05  REFC-CARGO-REF             PIC X(12).
           05  REFC-REMARKS               PIC X(120).
           05  REFC-COUNTRY-CODE          PIC X(2).
           05  REFC-PORT-OF-LOADING       PIC X(5).
           05  REFC-TREATY-REF            PIC X(12).
           05  REFC-QUANTITY              PIC S9(9) COMP.
           05  REFC-INSURED-NAME          PIC X(60).
           05  REFC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFC-CARGO-CLASS           PIC X(4).
           05  REFC-UPDATED-TS            PIC X(26).
           05  REFC-CANCELLED-FLAG        PIC X.
           05  REFC-FILLER          PIC X(23).
