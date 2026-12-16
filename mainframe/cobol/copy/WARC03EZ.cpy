      * ==================================================================
      * COPYBOOK : WARC03EZ - GULF CARGO WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARC03EZ.
           05  WARC-REC-TYPE        PIC X(2).
           05  WARC-WARRANTY-NO           PIC X(12).
           05  WARC-CARGO-REF             PIC X(10).
           05  WARC-PORT-OF-DISCHARGE     PIC X(5).
           05  WARC-CARGO-CLASS           PIC X(4).
           05  WARC-VOYAGE-REF            PIC X(16).
           05  WARC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARC-PRIORITY              PIC S9(9) COMP.
           05  WARC-INSURED-NAME          PIC X(60).
           05  WARC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARC-REMARKS               PIC X(120).
           05  WARC-QUANTITY              PIC S9(9) COMP.
           05  WARC-TREATY-REF            PIC X(12).
           05  WARC-FILLER          PIC X(27).
