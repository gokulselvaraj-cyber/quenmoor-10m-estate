      * ==================================================================
      * COPYBOOK : WARC016Z - APAC CARGO WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARC016Z.
           05  WARC-REC-TYPE        PIC X(2).
           05  WARC-WARRANTY-NO           PIC X(12).
           05  WARC-CARGO-REF             PIC X(12).
           05  WARC-CREATED-TS            PIC X(26).
           05  WARC-STATUS-CODE           PIC X(3).
           05  WARC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARC-PERIL-CODE            PIC X(4).
           05  WARC-CARGO-CLASS           PIC X(4).
           05  WARC-PRIORITY              PIC S9(9) COMP.
           05  WARC-REMARKS               PIC X(120).
           05  WARC-LINE-COUNT            PIC S9(9) COMP.
           05  WARC-COUNTRY-CODE          PIC X(2).
           05  WARC-SURVEYOR-REF          PIC X(12).
           05  WARC-CREATED-BY            PIC X(12).
           05  WARC-FILLER          PIC X(27).
