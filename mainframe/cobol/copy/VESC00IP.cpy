      * ==================================================================
      * COPYBOOK : VESC00IP - CARGO VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESC00IP.
           05  VESC-REC-TYPE        PIC X(2).
           05  VESC-VESSEL-NO             PIC X(12).
           05  VESC-CARGO-REF             PIC X(10).
           05  VESC-PERIL-CODE            PIC X(4).
           05  VESC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESC-CREATED-TS            PIC X(26).
           05  VESC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESC-VOYAGE-REF            PIC X(16).
           05  VESC-PORT-OF-LOADING       PIC X(5).
           05  VESC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESC-UPDATED-TS            PIC X(26).
           05  VESC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESC-APPROVED-FLAG         PIC X.
           05  VESC-VESSEL-NAME           PIC X(40).
           05  VESC-FILLER          PIC X(17).
