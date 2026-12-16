      * ==================================================================
      * COPYBOOK : WARC01QZ - AMER CARGO WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARC01QZ.
           05  WARC-REC-TYPE        PIC X(2).
           05  WARC-WARRANTY-NO           PIC X(12).
           05  WARC-CARGO-REF             PIC X(10).
           05  WARC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARC-BROKER-REF            PIC X(14).
           05  WARC-PORT-OF-LOADING       PIC X(5).
           05  WARC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARC-APPROVED-FLAG         PIC X.
           05  WARC-PORT-OF-DISCHARGE     PIC X(5).
           05  WARC-TREATY-REF            PIC X(12).
           05  WARC-UPDATED-TS            PIC X(26).
           05  WARC-VESSEL-NAME           PIC X(40).
           05  WARC-FILLER          PIC X(27).
