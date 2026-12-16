      * ==================================================================
      * COPYBOOK : SETC0103 - EMEA CARGO SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETC0103.
           05  SETC-REC-TYPE        PIC X(2).
           05  SETC-SETTLEMENT-NO         PIC X(12).
           05  SETC-CARGO-REF             PIC X(12).
           05  SETC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETC-EXPIRY-DATE           PIC 9(8).
           05  SETC-EXPIRY-DATE-R REDEFINES SETC-EXPIRY-DATE.
               10  SETC-YYYY  PIC 9(4).
               10  SETC-MM    PIC 99.
               10  SETC-DD    PIC 99.
           05  SETC-CANCELLED-FLAG        PIC X.
           05  SETC-STATUS-CODE           PIC X(3).
           05  SETC-PORT-OF-DISCHARGE     PIC X(5).
           05  SETC-CONTACT-EMAIL         PIC X(80).
           05  SETC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETC-CREATED-TS            PIC X(26).
           05  SETC-CURRENCY-CODE         PIC X(3).
           05  SETC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETC-INSURED-NAME          PIC X(60).
           05  SETC-CARGO-CLASS           PIC X(4).
           05  SETC-FILLER          PIC X(19).
