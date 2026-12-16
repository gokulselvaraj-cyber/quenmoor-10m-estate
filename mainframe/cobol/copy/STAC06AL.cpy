      * ==================================================================
      * COPYBOOK : STAC06AL - AMER1CARGO STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAC06AL.
           05  STAC-REC-TYPE        PIC X(2).
           05  STAC-STATEMENT-NO          PIC X(12).
           05  STAC-CARGO-REF             PIC X(10).
           05  STAC-INSURED-NAME          PIC X(60).
           05  STAC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAC-LINE-COUNT            PIC S9(9) COMP.
           05  STAC-CREATED-BY            PIC X(12).
           05  STAC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAC-APPROVED-FLAG         PIC X.
           05  STAC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAC-VOYAGE-REF            PIC X(16).
           05  STAC-PRIORITY              PIC S9(9) COMP.
           05  STAC-FILLER          PIC X(37).
