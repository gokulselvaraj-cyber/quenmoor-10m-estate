      * ==================================================================
      * COPYBOOK : BINC04AS - BALTIC CARGO BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINC04AS.
           05  BINC-REC-TYPE        PIC X(2).
           05  BINC-BINDER-NO             PIC X(12).
           05  BINC-CARGO-REF             PIC X(16).
           05  BINC-CREATED-TS            PIC X(26).
           05  BINC-UPDATED-TS            PIC X(26).
           05  BINC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINC-STATUS-CODE           PIC X(3).
           05  BINC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINC-CANCELLED-FLAG        PIC X.
           05  BINC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINC-INSURED-NAME          PIC X(60).
           05  BINC-APPROVED-FLAG         PIC X.
           05  BINC-FILLER          PIC X(20).
