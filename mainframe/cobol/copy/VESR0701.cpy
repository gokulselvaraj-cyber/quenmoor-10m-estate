      * ==================================================================
      * COPYBOOK : VESR0701 - NORDIC1REINSURANCE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESR0701.
           05  VESR-REC-TYPE        PIC X(2).
           05  VESR-VESSEL-NO             PIC X(12).
           05  VESR-REINSURANCE-REF       PIC X(10).
           05  VESR-INSURED-NAME          PIC X(60).
           05  VESR-TREATY-REF            PIC X(12).
           05  VESR-SURVEYOR-REF          PIC X(12).
           05  VESR-EXPIRY-DATE           PIC 9(8).
           05  VESR-EXPIRY-DATE-R REDEFINES VESR-EXPIRY-DATE.
               10  VESR-YYYY  PIC 9(4).
               10  VESR-MM    PIC 99.
               10  VESR-DD    PIC 99.
           05  VESR-CREATED-BY            PIC X(12).
           05  VESR-CANCELLED-FLAG        PIC X.
           05  VESR-SETTLEMENT-DATE       PIC 9(8).
           05  VESR-SETTLEMENT-DATE-R REDEFINES VESR-SETTLEMENT-DATE.
               10  VESR-YYYY  PIC 9(4).
               10  VESR-MM    PIC 99.
               10  VESR-DD    PIC 99.
           05  VESR-CARGO-CLASS           PIC X(4).
           05  VESR-STATUS-CODE           PIC X(3).
           05  VESR-CREATED-TS            PIC X(26).
           05  VESR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESR-FILLER          PIC X(17).
