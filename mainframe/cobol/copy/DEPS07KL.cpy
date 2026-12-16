      * ==================================================================
      * COPYBOOK : DEPS07KL - IBERIA1STORAGE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPS07KL.
           05  DEPS-REC-TYPE        PIC X(2).
           05  DEPS-DEPOT-NO              PIC X(12).
           05  DEPS-STORAGE-REF           PIC X(12).
           05  DEPS-LIEN-FLAG             PIC X.
           05  DEPS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPS-CARGO-CLASS           PIC X(4).
           05  DEPS-SETTLEMENT-DATE       PIC 9(8).
           05  DEPS-SETTLEMENT-DATE-R REDEFINES DEPS-SETTLEMENT-DATE.
               10  DEPS-YYYY  PIC 9(4).
               10  DEPS-MM    PIC 99.
               10  DEPS-DD    PIC 99.
           05  DEPS-SURVEYOR-REF          PIC X(12).
           05  DEPS-REMARKS               PIC X(120).
           05  DEPS-FILLER          PIC X(37).
