      * ==================================================================
      * COPYBOOK : CONT02L0 - NORDIC TRANSIT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONT02L0.
           05  CONT-REC-TYPE        PIC X(2).
           05  CONT-CONDITION-NO          PIC X(12).
           05  CONT-TRANSIT-REF           PIC X(12).
           05  CONT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONT-VESSEL-NAME           PIC X(40).
           05  CONT-CREATED-TS            PIC X(26).
           05  CONT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONT-PRIORITY              PIC S9(9) COMP.
           05  CONT-CARGO-CLASS           PIC X(4).
           05  CONT-PORT-OF-DISCHARGE     PIC X(5).
           05  CONT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONT-INSURED-NAME          PIC X(60).
           05  CONT-FILLER          PIC X(28).
