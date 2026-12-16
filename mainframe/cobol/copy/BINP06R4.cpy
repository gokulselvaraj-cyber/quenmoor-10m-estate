      * ==================================================================
      * COPYBOOK : BINP06R4 - NORDIC1PROJECT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINP06R4.
           05  BINP-REC-TYPE        PIC X(2).
           05  BINP-BINDER-NO             PIC X(12).
           05  BINP-PROJECT-REF           PIC X(12).
           05  BINP-EXPIRY-DATE           PIC 9(8).
           05  BINP-EXPIRY-DATE-R REDEFINES BINP-EXPIRY-DATE.
               10  BINP-YYYY  PIC 9(4).
               10  BINP-MM    PIC 99.
               10  BINP-DD    PIC 99.
           05  BINP-PERIL-CODE            PIC X(4).
           05  BINP-CARGO-CLASS           PIC X(4).
           05  BINP-TREATY-REF            PIC X(12).
           05  BINP-LIEN-FLAG             PIC X.
           05  BINP-CONTACT-EMAIL         PIC X(80).
           05  BINP-SETTLEMENT-DATE       PIC 9(8).
           05  BINP-SETTLEMENT-DATE-R REDEFINES BINP-SETTLEMENT-DATE.
               10  BINP-YYYY  PIC 9(4).
               10  BINP-MM    PIC 99.
               10  BINP-DD    PIC 99.
           05  BINP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINP-CANCELLED-FLAG        PIC X.
           05  BINP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINP-FILLER          PIC X(32).
