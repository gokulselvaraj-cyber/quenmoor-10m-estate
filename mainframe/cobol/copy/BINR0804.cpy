      * ==================================================================
      * COPYBOOK : BINR0804 - GULF1REINSURANCE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINR0804.
           05  BINR-REC-TYPE        PIC X(2).
           05  BINR-BINDER-NO             PIC X(12).
           05  BINR-REINSURANCE-REF       PIC X(16).
           05  BINR-SETTLEMENT-DATE       PIC 9(8).
           05  BINR-SETTLEMENT-DATE-R REDEFINES BINR-SETTLEMENT-DATE.
               10  BINR-YYYY  PIC 9(4).
               10  BINR-MM    PIC 99.
               10  BINR-DD    PIC 99.
           05  BINR-LIEN-FLAG             PIC X.
           05  BINR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINR-PERIL-CODE            PIC X(4).
           05  BINR-CANCELLED-FLAG        PIC X.
           05  BINR-EXPIRY-DATE           PIC 9(8).
           05  BINR-EXPIRY-DATE-R REDEFINES BINR-EXPIRY-DATE.
               10  BINR-YYYY  PIC 9(4).
               10  BINR-MM    PIC 99.
               10  BINR-DD    PIC 99.
           05  BINR-APPROVED-FLAG         PIC X.
           05  BINR-LINE-COUNT            PIC S9(9) COMP.
           05  BINR-FILLER          PIC X(20).
