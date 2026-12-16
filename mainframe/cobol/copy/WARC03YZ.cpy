      * ==================================================================
      * COPYBOOK : WARC03YZ - BALTIC CARGO WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARC03YZ.
           05  WARC-REC-TYPE        PIC X(2).
           05  WARC-WARRANTY-NO           PIC X(12).
           05  WARC-CARGO-REF             PIC X(16).
           05  WARC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARC-INSURED-NAME          PIC X(60).
           05  WARC-APPROVED-FLAG         PIC X.
           05  WARC-VESSEL-NAME           PIC X(40).
           05  WARC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARC-STATUS-CODE           PIC X(3).
           05  WARC-VOYAGE-REF            PIC X(16).
           05  WARC-COUNTRY-CODE          PIC X(2).
           05  WARC-LIEN-FLAG             PIC X.
           05  WARC-UPDATED-TS            PIC X(26).
           05  WARC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARC-BROKER-REF            PIC X(14).
           05  WARC-FILLER          PIC X(27).
