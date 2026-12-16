      * ==================================================================
      * COPYBOOK : WARC002Z - CARGO WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARC002Z.
           05  WARC-REC-TYPE        PIC X(2).
           05  WARC-WARRANTY-NO           PIC X(12).
           05  WARC-CARGO-REF             PIC X(16).
           05  WARC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARC-QUANTITY              PIC S9(9) COMP.
           05  WARC-LINE-COUNT            PIC S9(9) COMP.
           05  WARC-CREATED-TS            PIC X(26).
           05  WARC-CONTACT-EMAIL         PIC X(80).
           05  WARC-VOYAGE-REF            PIC X(16).
           05  WARC-COUNTRY-CODE          PIC X(2).
           05  WARC-FILLER          PIC X(27).
