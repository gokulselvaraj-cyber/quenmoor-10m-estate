      * ==================================================================
      * COPYBOOK : DOCF01LC - APAC FLEET DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCF01LC.
           05  DOCF-REC-TYPE        PIC X(2).
           05  DOCF-DOCUMENT-NO           PIC X(12).
           05  DOCF-FLEET-REF             PIC X(16).
           05  DOCF-APPROVED-FLAG         PIC X.
           05  DOCF-CURRENCY-CODE         PIC X(3).
           05  DOCF-INSURED-NAME          PIC X(60).
           05  DOCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCF-EXPIRY-DATE           PIC 9(8).
           05  DOCF-EXPIRY-DATE-R REDEFINES DOCF-EXPIRY-DATE.
               10  DOCF-YYYY  PIC 9(4).
               10  DOCF-MM    PIC 99.
               10  DOCF-DD    PIC 99.
           05  DOCF-CREATED-BY            PIC X(12).
           05  DOCF-CARGO-CLASS           PIC X(4).
           05  DOCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCF-UPDATED-TS            PIC X(26).
           05  DOCF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCF-FILLER          PIC X(16).
