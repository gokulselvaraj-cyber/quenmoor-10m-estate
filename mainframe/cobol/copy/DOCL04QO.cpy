      * ==================================================================
      * COPYBOOK : DOCL04QO - LEVANT LIABILITY DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCL04QO.
           05  DOCL-REC-TYPE        PIC X(2).
           05  DOCL-DOCUMENT-NO           PIC X(12).
           05  DOCL-LIABILITY-REF         PIC X(12).
           05  DOCL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCL-EFFECTIVE-DATE        PIC 9(8).
           05  DOCL-EFFECTIVE-DATE-R REDEFINES DOCL-EFFECTIVE-DATE.
               10  DOCL-YYYY  PIC 9(4).
               10  DOCL-MM    PIC 99.
               10  DOCL-DD    PIC 99.
           05  DOCL-CREATED-BY            PIC X(12).
           05  DOCL-EXPIRY-DATE           PIC 9(8).
           05  DOCL-EXPIRY-DATE-R REDEFINES DOCL-EXPIRY-DATE.
               10  DOCL-YYYY  PIC 9(4).
               10  DOCL-MM    PIC 99.
               10  DOCL-DD    PIC 99.
           05  DOCL-CARGO-CLASS           PIC X(4).
           05  DOCL-STATUS-CODE           PIC X(3).
           05  DOCL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCL-INSURED-NAME          PIC X(60).
           05  DOCL-REMARKS               PIC X(120).
           05  DOCL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCL-PERIL-CODE            PIC X(4).
           05  DOCL-FILLER          PIC X(16).
