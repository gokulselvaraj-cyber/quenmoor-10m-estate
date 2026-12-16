      * ==================================================================
      * COPYBOOK : INCH00L1 - EMEA HULL INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCH00L1.
           05  INCH-REC-TYPE        PIC X(2).
           05  INCH-INCIDENT-NO           PIC X(12).
           05  INCH-HULL-REF              PIC X(12).
           05  INCH-APPROVED-FLAG         PIC X.
           05  INCH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCH-CANCELLED-FLAG        PIC X.
           05  INCH-QUANTITY              PIC S9(9) COMP.
           05  INCH-CARGO-CLASS           PIC X(4).
           05  INCH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCH-CREATED-TS            PIC X(26).
           05  INCH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCH-FILLER          PIC X(29).
