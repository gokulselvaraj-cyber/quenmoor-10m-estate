      * ==================================================================
      * COPYBOOK : STAC04ML - LEVANT CARGO STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAC04ML.
           05  STAC-REC-TYPE        PIC X(2).
           05  STAC-STATEMENT-NO          PIC X(12).
           05  STAC-CARGO-REF             PIC X(12).
           05  STAC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAC-COUNTRY-CODE          PIC X(2).
           05  STAC-INSURED-NAME          PIC X(60).
           05  STAC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAC-LINE-COUNT            PIC S9(9) COMP.
           05  STAC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAC-VESSEL-NAME           PIC X(40).
           05  STAC-FILLER          PIC X(37).
