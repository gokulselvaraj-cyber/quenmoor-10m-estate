      * ==================================================================
      * COPYBOOK : REFC06XJ - NORDIC1CARGO REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFC06XJ.
           05  REFC-REC-TYPE        PIC X(2).
           05  REFC-REFERRAL-NO           PIC X(12).
           05  REFC-CARGO-REF             PIC X(10).
           05  REFC-INSURED-NAME          PIC X(60).
           05  REFC-CREATED-TS            PIC X(26).
           05  REFC-COUNTRY-CODE          PIC X(2).
           05  REFC-REMARKS               PIC X(120).
           05  REFC-CANCELLED-FLAG        PIC X.
           05  REFC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFC-BROKER-REF            PIC X(14).
           05  REFC-CREATED-BY            PIC X(12).
           05  REFC-EFFECTIVE-DATE        PIC 9(8).
           05  REFC-EFFECTIVE-DATE-R REDEFINES REFC-EFFECTIVE-DATE.
               10  REFC-YYYY  PIC 9(4).
               10  REFC-MM    PIC 99.
               10  REFC-DD    PIC 99.
           05  REFC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFC-SETTLEMENT-DATE       PIC 9(8).
           05  REFC-SETTLEMENT-DATE-R REDEFINES REFC-SETTLEMENT-DATE.
               10  REFC-YYYY  PIC 9(4).
               10  REFC-MM    PIC 99.
               10  REFC-DD    PIC 99.
           05  REFC-FILLER          PIC X(23).
