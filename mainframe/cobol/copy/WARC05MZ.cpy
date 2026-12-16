      * ==================================================================
      * COPYBOOK : WARC05MZ - APAC1CARGO WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARC05MZ.
           05  WARC-REC-TYPE        PIC X(2).
           05  WARC-WARRANTY-NO           PIC X(12).
           05  WARC-CARGO-REF             PIC X(16).
           05  WARC-EXPIRY-DATE           PIC 9(8).
           05  WARC-EXPIRY-DATE-R REDEFINES WARC-EXPIRY-DATE.
               10  WARC-YYYY  PIC 9(4).
               10  WARC-MM    PIC 99.
               10  WARC-DD    PIC 99.
           05  WARC-CREATED-BY            PIC X(12).
           05  WARC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARC-INSURED-NAME          PIC X(60).
           05  WARC-COUNTRY-CODE          PIC X(2).
           05  WARC-VOYAGE-REF            PIC X(16).
           05  WARC-QUANTITY              PIC S9(9) COMP.
           05  WARC-CONTACT-EMAIL         PIC X(80).
           05  WARC-PORT-OF-LOADING       PIC X(5).
           05  WARC-BROKER-REF            PIC X(14).
           05  WARC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARC-FILLER          PIC X(27).
