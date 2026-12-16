      * ==================================================================
      * COPYBOOK : BINC00YS - EMEA CARGO BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINC00YS.
           05  BINC-REC-TYPE        PIC X(2).
           05  BINC-BINDER-NO             PIC X(12).
           05  BINC-CARGO-REF             PIC X(12).
           05  BINC-SETTLEMENT-DATE       PIC 9(8).
           05  BINC-SETTLEMENT-DATE-R REDEFINES BINC-SETTLEMENT-DATE.
               10  BINC-YYYY  PIC 9(4).
               10  BINC-MM    PIC 99.
               10  BINC-DD    PIC 99.
           05  BINC-CARGO-CLASS           PIC X(4).
           05  BINC-QUANTITY              PIC S9(9) COMP.
           05  BINC-INSURED-NAME          PIC X(60).
           05  BINC-PERIL-CODE            PIC X(4).
           05  BINC-TREATY-REF            PIC X(12).
           05  BINC-UPDATED-TS            PIC X(26).
           05  BINC-VOYAGE-REF            PIC X(16).
           05  BINC-LINE-COUNT            PIC S9(9) COMP.
           05  BINC-CANCELLED-FLAG        PIC X.
           05  BINC-VESSEL-NAME           PIC X(40).
           05  BINC-CREATED-BY            PIC X(12).
           05  BINC-FILLER          PIC X(20).
