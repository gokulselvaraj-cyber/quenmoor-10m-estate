      * ==================================================================
      * COPYBOOK : DEPS04SL - LEVANT STORAGE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPS04SL.
           05  DEPS-REC-TYPE        PIC X(2).
           05  DEPS-DEPOT-NO              PIC X(12).
           05  DEPS-STORAGE-REF           PIC X(16).
           05  DEPS-CARGO-CLASS           PIC X(4).
           05  DEPS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPS-BROKER-REF            PIC X(14).
           05  DEPS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPS-SETTLEMENT-DATE       PIC 9(8).
           05  DEPS-SETTLEMENT-DATE-R REDEFINES DEPS-SETTLEMENT-DATE.
               10  DEPS-YYYY  PIC 9(4).
               10  DEPS-MM    PIC 99.
               10  DEPS-DD    PIC 99.
           05  DEPS-APPROVED-FLAG         PIC X.
           05  DEPS-CANCELLED-FLAG        PIC X.
           05  DEPS-EXPIRY-DATE           PIC 9(8).
           05  DEPS-EXPIRY-DATE-R REDEFINES DEPS-EXPIRY-DATE.
               10  DEPS-YYYY  PIC 9(4).
               10  DEPS-MM    PIC 99.
               10  DEPS-DD    PIC 99.
           05  DEPS-FILLER          PIC X(37).
