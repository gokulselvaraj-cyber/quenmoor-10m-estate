      * ==================================================================
      * COPYBOOK : WARC00MZ - EMEA CARGO WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARC00MZ.
           05  WARC-REC-TYPE        PIC X(2).
           05  WARC-WARRANTY-NO           PIC X(12).
           05  WARC-CARGO-REF             PIC X(12).
           05  WARC-REMARKS               PIC X(120).
           05  WARC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARC-QUANTITY              PIC S9(9) COMP.
           05  WARC-PORT-OF-DISCHARGE     PIC X(5).
           05  WARC-CANCELLED-FLAG        PIC X.
           05  WARC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARC-BROKER-REF            PIC X(14).
           05  WARC-PRIORITY              PIC S9(9) COMP.
           05  WARC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARC-FILLER          PIC X(27).
