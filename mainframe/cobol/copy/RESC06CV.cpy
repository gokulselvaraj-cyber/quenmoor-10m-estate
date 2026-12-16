      * ==================================================================
      * COPYBOOK : RESC06CV - AMER1CARGO RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESC06CV.
           05  RESC-REC-TYPE        PIC X(2).
           05  RESC-RESERVE-NO            PIC X(12).
           05  RESC-CARGO-REF             PIC X(12).
           05  RESC-CARGO-CLASS           PIC X(4).
           05  RESC-LIEN-FLAG             PIC X.
           05  RESC-VESSEL-NAME           PIC X(40).
           05  RESC-VOYAGE-REF            PIC X(16).
           05  RESC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESC-LINE-COUNT            PIC S9(9) COMP.
           05  RESC-UPDATED-TS            PIC X(26).
           05  RESC-CURRENCY-CODE         PIC X(3).
           05  RESC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESC-FILLER          PIC X(23).
