      * ==================================================================
      * COPYBOOK : PORC0112 - EMEA CARGO PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORC0112.
           05  PORC-REC-TYPE        PIC X(2).
           05  PORC-PORT-NO               PIC X(12).
           05  PORC-CARGO-REF             PIC X(16).
           05  PORC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORC-APPROVED-FLAG         PIC X.
           05  PORC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORC-INSURED-NAME          PIC X(60).
           05  PORC-PERIL-CODE            PIC X(4).
           05  PORC-CANCELLED-FLAG        PIC X.
           05  PORC-CARGO-CLASS           PIC X(4).
           05  PORC-FILLER          PIC X(30).
