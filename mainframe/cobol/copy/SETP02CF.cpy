      * ==================================================================
      * COPYBOOK : SETP02CF - NORDIC PROJECT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETP02CF.
           05  SETP-REC-TYPE        PIC X(2).
           05  SETP-SETTLEMENT-NO         PIC X(12).
           05  SETP-PROJECT-REF           PIC X(10).
           05  SETP-CARGO-CLASS           PIC X(4).
           05  SETP-CREATED-BY            PIC X(12).
           05  SETP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETP-VESSEL-NAME           PIC X(40).
           05  SETP-CREATED-TS            PIC X(26).
           05  SETP-SETTLEMENT-DATE       PIC 9(8).
           05  SETP-SETTLEMENT-DATE-R REDEFINES SETP-SETTLEMENT-DATE.
               10  SETP-YYYY  PIC 9(4).
               10  SETP-MM    PIC 99.
               10  SETP-DD    PIC 99.
           05  SETP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETP-UPDATED-TS            PIC X(26).
           05  SETP-PERIL-CODE            PIC X(4).
           05  SETP-BROKER-REF            PIC X(14).
           05  SETP-APPROVED-FLAG         PIC X.
           05  SETP-EFFECTIVE-DATE        PIC 9(8).
           05  SETP-EFFECTIVE-DATE-R REDEFINES SETP-EFFECTIVE-DATE.
               10  SETP-YYYY  PIC 9(4).
               10  SETP-MM    PIC 99.
               10  SETP-DD    PIC 99.
           05  SETP-FILLER          PIC X(31).
