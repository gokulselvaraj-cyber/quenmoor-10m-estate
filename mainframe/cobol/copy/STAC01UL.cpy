      * ==================================================================
      * COPYBOOK : STAC01UL - AMER CARGO STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAC01UL.
           05  STAC-REC-TYPE        PIC X(2).
           05  STAC-STATEMENT-NO          PIC X(12).
           05  STAC-CARGO-REF             PIC X(12).
           05  STAC-STATUS-CODE           PIC X(3).
           05  STAC-PERIL-CODE            PIC X(4).
           05  STAC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAC-PRIORITY              PIC S9(9) COMP.
           05  STAC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAC-INSURED-NAME          PIC X(60).
           05  STAC-FILLER          PIC X(37).
