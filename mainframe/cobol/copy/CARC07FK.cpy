      * ==================================================================
      * COPYBOOK : CARC07FK - IBERIA1CARGO CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARC07FK.
           05  CARC-REC-TYPE        PIC X(2).
           05  CARC-CARRIER-NO            PIC X(12).
           05  CARC-CARGO-REF             PIC X(16).
           05  CARC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARC-CARGO-CLASS           PIC X(4).
           05  CARC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARC-SURVEYOR-REF          PIC X(12).
           05  CARC-PORT-OF-LOADING       PIC X(5).
           05  CARC-CURRENCY-CODE         PIC X(3).
           05  CARC-EXPIRY-DATE           PIC 9(8).
           05  CARC-EXPIRY-DATE-R REDEFINES CARC-EXPIRY-DATE.
               10  CARC-YYYY  PIC 9(4).
               10  CARC-MM    PIC 99.
               10  CARC-DD    PIC 99.
           05  CARC-LIEN-FLAG             PIC X.
           05  CARC-FILLER          PIC X(24).
