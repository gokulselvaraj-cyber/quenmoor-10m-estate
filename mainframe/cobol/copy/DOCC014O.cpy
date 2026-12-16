      * ==================================================================
      * COPYBOOK : DOCC014O - APAC CARGO DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCC014O.
           05  DOCC-REC-TYPE        PIC X(2).
           05  DOCC-DOCUMENT-NO           PIC X(12).
           05  DOCC-CARGO-REF             PIC X(16).
           05  DOCC-LIEN-FLAG             PIC X.
           05  DOCC-COUNTRY-CODE          PIC X(2).
           05  DOCC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCC-PORT-OF-LOADING       PIC X(5).
           05  DOCC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCC-UPDATED-TS            PIC X(26).
           05  DOCC-BROKER-REF            PIC X(14).
           05  DOCC-PERIL-CODE            PIC X(4).
           05  DOCC-FILLER          PIC X(16).
