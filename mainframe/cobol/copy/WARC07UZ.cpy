      * ==================================================================
      * COPYBOOK : WARC07UZ - GULF1CARGO WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARC07UZ.
           05  WARC-REC-TYPE        PIC X(2).
           05  WARC-WARRANTY-NO           PIC X(12).
           05  WARC-CARGO-REF             PIC X(10).
           05  WARC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARC-REMARKS               PIC X(120).
           05  WARC-CREATED-BY            PIC X(12).
           05  WARC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARC-LIEN-FLAG             PIC X.
           05  WARC-PORT-OF-DISCHARGE     PIC X(5).
           05  WARC-BROKER-REF            PIC X(14).
           05  WARC-PRIORITY              PIC S9(9) COMP.
           05  WARC-EXPIRY-DATE           PIC 9(8).
           05  WARC-EXPIRY-DATE-R REDEFINES WARC-EXPIRY-DATE.
               10  WARC-YYYY  PIC 9(4).
               10  WARC-MM    PIC 99.
               10  WARC-DD    PIC 99.
           05  WARC-CURRENCY-CODE         PIC X(3).
           05  WARC-FILLER          PIC X(27).
