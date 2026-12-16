      * ==================================================================
      * COPYBOOK : TARR06TT - NORDIC1REINSURANCE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARR06TT.
           05  TARR-REC-TYPE        PIC X(2).
           05  TARR-TARIFF-NO             PIC X(12).
           05  TARR-REINSURANCE-REF       PIC X(12).
           05  TARR-CARGO-CLASS           PIC X(4).
           05  TARR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARR-PERIL-CODE            PIC X(4).
           05  TARR-LINE-COUNT            PIC S9(9) COMP.
           05  TARR-CANCELLED-FLAG        PIC X.
           05  TARR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARR-APPROVED-FLAG         PIC X.
           05  TARR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARR-FILLER          PIC X(33).
