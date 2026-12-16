      * ==================================================================
      * COPYBOOK : STAC006L - CARGO STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAC006L.
           05  STAC-REC-TYPE        PIC X(2).
           05  STAC-STATEMENT-NO          PIC X(12).
           05  STAC-CARGO-REF             PIC X(16).
           05  STAC-LIEN-FLAG             PIC X.
           05  STAC-COUNTRY-CODE          PIC X(2).
           05  STAC-PORT-OF-DISCHARGE     PIC X(5).
           05  STAC-CREATED-TS            PIC X(26).
           05  STAC-QUANTITY              PIC S9(9) COMP.
           05  STAC-CONTACT-EMAIL         PIC X(80).
           05  STAC-CURRENCY-CODE         PIC X(3).
           05  STAC-FILLER          PIC X(37).
