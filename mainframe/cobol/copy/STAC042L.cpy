      * ==================================================================
      * COPYBOOK : STAC042L - BALTIC CARGO STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAC042L.
           05  STAC-REC-TYPE        PIC X(2).
           05  STAC-STATEMENT-NO          PIC X(12).
           05  STAC-CARGO-REF             PIC X(10).
           05  STAC-CREATED-BY            PIC X(12).
           05  STAC-UPDATED-TS            PIC X(26).
           05  STAC-INSURED-NAME          PIC X(60).
           05  STAC-PORT-OF-DISCHARGE     PIC X(5).
           05  STAC-REMARKS               PIC X(120).
           05  STAC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAC-PORT-OF-LOADING       PIC X(5).
           05  STAC-FILLER          PIC X(37).
