      * ==================================================================
      * COPYBOOK : BINP0534 - EMEA1PROJECT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINP0534.
           05  BINP-REC-TYPE        PIC X(2).
           05  BINP-BINDER-NO             PIC X(12).
           05  BINP-PROJECT-REF           PIC X(12).
           05  BINP-SETTLEMENT-DATE       PIC 9(8).
           05  BINP-SETTLEMENT-DATE-R REDEFINES BINP-SETTLEMENT-DATE.
               10  BINP-YYYY  PIC 9(4).
               10  BINP-MM    PIC 99.
               10  BINP-DD    PIC 99.
           05  BINP-CONTACT-EMAIL         PIC X(80).
           05  BINP-REMARKS               PIC X(120).
           05  BINP-BROKER-REF            PIC X(14).
           05  BINP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINP-CREATED-BY            PIC X(12).
           05  BINP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINP-STATUS-CODE           PIC X(3).
           05  BINP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINP-CANCELLED-FLAG        PIC X.
           05  BINP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINP-PORT-OF-LOADING       PIC X(5).
           05  BINP-FILLER          PIC X(32).
