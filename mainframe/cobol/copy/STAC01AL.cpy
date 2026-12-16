      * ==================================================================
      * COPYBOOK : STAC01AL - APAC CARGO STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAC01AL.
           05  STAC-REC-TYPE        PIC X(2).
           05  STAC-STATEMENT-NO          PIC X(12).
           05  STAC-CARGO-REF             PIC X(10).
           05  STAC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAC-LINE-COUNT            PIC S9(9) COMP.
           05  STAC-PERIL-CODE            PIC X(4).
           05  STAC-SURVEYOR-REF          PIC X(12).
           05  STAC-SETTLEMENT-DATE       PIC 9(8).
           05  STAC-SETTLEMENT-DATE-R REDEFINES STAC-SETTLEMENT-DATE.
               10  STAC-YYYY  PIC 9(4).
               10  STAC-MM    PIC 99.
               10  STAC-DD    PIC 99.
           05  STAC-UPDATED-TS            PIC X(26).
           05  STAC-QUANTITY              PIC S9(9) COMP.
           05  STAC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAC-PORT-OF-DISCHARGE     PIC X(5).
           05  STAC-FILLER          PIC X(37).
