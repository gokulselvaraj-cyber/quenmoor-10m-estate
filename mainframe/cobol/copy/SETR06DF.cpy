      * ==================================================================
      * COPYBOOK : SETR06DF - AMER1REINSURANCE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETR06DF.
           05  SETR-REC-TYPE        PIC X(2).
           05  SETR-SETTLEMENT-NO         PIC X(12).
           05  SETR-REINSURANCE-REF       PIC X(16).
           05  SETR-CANCELLED-FLAG        PIC X.
           05  SETR-CURRENCY-CODE         PIC X(3).
           05  SETR-SETTLEMENT-DATE       PIC 9(8).
           05  SETR-SETTLEMENT-DATE-R REDEFINES SETR-SETTLEMENT-DATE.
               10  SETR-YYYY  PIC 9(4).
               10  SETR-MM    PIC 99.
               10  SETR-DD    PIC 99.
           05  SETR-CREATED-BY            PIC X(12).
           05  SETR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETR-SURVEYOR-REF          PIC X(12).
           05  SETR-APPROVED-FLAG         PIC X.
           05  SETR-FILLER          PIC X(19).
