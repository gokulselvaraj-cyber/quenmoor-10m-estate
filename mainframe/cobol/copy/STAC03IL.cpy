      * ==================================================================
      * COPYBOOK : STAC03IL - GULF CARGO STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAC03IL.
           05  STAC-REC-TYPE        PIC X(2).
           05  STAC-STATEMENT-NO          PIC X(12).
           05  STAC-CARGO-REF             PIC X(10).
           05  STAC-SETTLEMENT-DATE       PIC 9(8).
           05  STAC-SETTLEMENT-DATE-R REDEFINES STAC-SETTLEMENT-DATE.
               10  STAC-YYYY  PIC 9(4).
               10  STAC-MM    PIC 99.
               10  STAC-DD    PIC 99.
           05  STAC-PORT-OF-DISCHARGE     PIC X(5).
           05  STAC-REMARKS               PIC X(120).
           05  STAC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAC-APPROVED-FLAG         PIC X.
           05  STAC-QUANTITY              PIC S9(9) COMP.
           05  STAC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAC-FILLER          PIC X(37).
