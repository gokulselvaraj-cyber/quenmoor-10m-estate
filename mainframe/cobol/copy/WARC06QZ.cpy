      * ==================================================================
      * COPYBOOK : WARC06QZ - NORDIC1CARGO WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARC06QZ.
           05  WARC-REC-TYPE        PIC X(2).
           05  WARC-WARRANTY-NO           PIC X(12).
           05  WARC-CARGO-REF             PIC X(16).
           05  WARC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARC-CURRENCY-CODE         PIC X(3).
           05  WARC-CONTACT-EMAIL         PIC X(80).
           05  WARC-COUNTRY-CODE          PIC X(2).
           05  WARC-LINE-COUNT            PIC S9(9) COMP.
           05  WARC-LIEN-FLAG             PIC X.
           05  WARC-STATUS-CODE           PIC X(3).
           05  WARC-INSURED-NAME          PIC X(60).
           05  WARC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARC-PORT-OF-LOADING       PIC X(5).
           05  WARC-REMARKS               PIC X(120).
           05  WARC-TREATY-REF            PIC X(12).
           05  WARC-FILLER          PIC X(27).
