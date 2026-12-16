      * ==================================================================
      * COPYBOOK : BINP00N4 - EMEA PROJECT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINP00N4.
           05  BINP-REC-TYPE        PIC X(2).
           05  BINP-BINDER-NO             PIC X(12).
           05  BINP-PROJECT-REF           PIC X(12).
           05  BINP-COUNTRY-CODE          PIC X(2).
           05  BINP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINP-PERIL-CODE            PIC X(4).
           05  BINP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINP-CARGO-CLASS           PIC X(4).
           05  BINP-PORT-OF-DISCHARGE     PIC X(5).
           05  BINP-FILLER          PIC X(32).
