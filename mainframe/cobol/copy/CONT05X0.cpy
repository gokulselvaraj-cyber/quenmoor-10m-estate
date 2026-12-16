      * ==================================================================
      * COPYBOOK : CONT05X0 - APAC1TRANSIT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONT05X0.
           05  CONT-REC-TYPE        PIC X(2).
           05  CONT-CONDITION-NO          PIC X(12).
           05  CONT-TRANSIT-REF           PIC X(10).
           05  CONT-CURRENCY-CODE         PIC X(3).
           05  CONT-VESSEL-NAME           PIC X(40).
           05  CONT-PORT-OF-LOADING       PIC X(5).
           05  CONT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONT-CARGO-CLASS           PIC X(4).
           05  CONT-PORT-OF-DISCHARGE     PIC X(5).
           05  CONT-LIEN-FLAG             PIC X.
           05  CONT-CREATED-BY            PIC X(12).
           05  CONT-FILLER          PIC X(28).
