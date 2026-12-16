      * ==================================================================
      * COPYBOOK : COVC02I6 - NORDIC CARGO COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVC02I6.
           05  COVC-REC-TYPE        PIC X(2).
           05  COVC-COVERAGE-NO           PIC X(12).
           05  COVC-CARGO-REF             PIC X(10).
           05  COVC-COUNTRY-CODE          PIC X(2).
           05  COVC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVC-PORT-OF-DISCHARGE     PIC X(5).
           05  COVC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVC-VESSEL-NAME           PIC X(40).
           05  COVC-FILLER          PIC X(22).
