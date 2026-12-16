      * ==================================================================
      * COPYBOOK : BINP0034 - PROJECT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINP0034.
           05  BINP-REC-TYPE        PIC X(2).
           05  BINP-BINDER-NO             PIC X(12).
           05  BINP-PROJECT-REF           PIC X(16).
           05  BINP-INSURED-NAME          PIC X(60).
           05  BINP-EFFECTIVE-DATE        PIC 9(8).
           05  BINP-EFFECTIVE-DATE-R REDEFINES BINP-EFFECTIVE-DATE.
               10  BINP-YYYY  PIC 9(4).
               10  BINP-MM    PIC 99.
               10  BINP-DD    PIC 99.
           05  BINP-VESSEL-NAME           PIC X(40).
           05  BINP-VOYAGE-REF            PIC X(16).
           05  BINP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINP-SURVEYOR-REF          PIC X(12).
           05  BINP-CARGO-CLASS           PIC X(4).
           05  BINP-CREATED-TS            PIC X(26).
           05  BINP-FILLER          PIC X(32).
