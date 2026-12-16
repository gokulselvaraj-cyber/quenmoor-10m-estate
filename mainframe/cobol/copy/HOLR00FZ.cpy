      * ==================================================================
      * COPYBOOK : HOLR00FZ - REINSURANCE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLR00FZ.
           05  HOLR-REC-TYPE        PIC X(2).
           05  HOLR-HOLD-NO               PIC X(12).
           05  HOLR-REINSURANCE-REF       PIC X(10).
           05  HOLR-CARGO-CLASS           PIC X(4).
           05  HOLR-COUNTRY-CODE          PIC X(2).
           05  HOLR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLR-PRIORITY              PIC S9(9) COMP.
           05  HOLR-STATUS-CODE           PIC X(3).
           05  HOLR-BROKER-REF            PIC X(14).
           05  HOLR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLR-FILLER          PIC X(39).
