      * ==================================================================
      * COPYBOOK : REFC01DJ - APAC CARGO REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFC01DJ.
           05  REFC-REC-TYPE        PIC X(2).
           05  REFC-REFERRAL-NO           PIC X(12).
           05  REFC-CARGO-REF             PIC X(10).
           05  REFC-TREATY-REF            PIC X(12).
           05  REFC-CANCELLED-FLAG        PIC X.
           05  REFC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFC-SETTLEMENT-DATE       PIC 9(8).
           05  REFC-SETTLEMENT-DATE-R REDEFINES REFC-SETTLEMENT-DATE.
               10  REFC-YYYY  PIC 9(4).
               10  REFC-MM    PIC 99.
               10  REFC-DD    PIC 99.
           05  REFC-CREATED-BY            PIC X(12).
           05  REFC-CONTACT-EMAIL         PIC X(80).
           05  REFC-CURRENCY-CODE         PIC X(3).
           05  REFC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFC-SURVEYOR-REF          PIC X(12).
           05  REFC-INSURED-NAME          PIC X(60).
           05  REFC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFC-FILLER          PIC X(23).
