      * ==================================================================
      * COPYBOOK : REFH00B7 - HULL REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFH00B7.
           05  REFH-REC-TYPE        PIC X(2).
           05  REFH-REFERRAL-NO           PIC X(12).
           05  REFH-HULL-REF              PIC X(10).
           05  REFH-STATUS-CODE           PIC X(3).
           05  REFH-BROKER-REF            PIC X(14).
           05  REFH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFH-CARGO-CLASS           PIC X(4).
           05  REFH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFH-EXPIRY-DATE           PIC 9(8).
           05  REFH-EXPIRY-DATE-R REDEFINES REFH-EXPIRY-DATE.
               10  REFH-YYYY  PIC 9(4).
               10  REFH-MM    PIC 99.
               10  REFH-DD    PIC 99.
           05  REFH-CREATED-TS            PIC X(26).
           05  REFH-FILLER          PIC X(35).
