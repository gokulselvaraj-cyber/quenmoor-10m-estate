      * ==================================================================
      * COPYBOOK : BORC02X9 - IBERIA CARGO BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORC02X9.
           05  BORC-REC-TYPE        PIC X(2).
           05  BORC-BORDEREAU-NO          PIC X(12).
           05  BORC-CARGO-REF             PIC X(12).
           05  BORC-LINE-COUNT            PIC S9(9) COMP.
           05  BORC-UPDATED-TS            PIC X(26).
           05  BORC-CREATED-BY            PIC X(12).
           05  BORC-VOYAGE-REF            PIC X(16).
           05  BORC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORC-STATUS-CODE           PIC X(3).
           05  BORC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORC-INSURED-NAME          PIC X(60).
           05  BORC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORC-LIEN-FLAG             PIC X.
           05  BORC-FILLER          PIC X(37).
