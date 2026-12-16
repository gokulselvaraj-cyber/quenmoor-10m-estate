      * ==================================================================
      * COPYBOOK : RENC05WT - APAC1CARGO RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENC05WT.
           05  RENC-REC-TYPE        PIC X(2).
           05  RENC-RENEWAL-NO            PIC X(12).
           05  RENC-CARGO-REF             PIC X(16).
           05  RENC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENC-REMARKS               PIC X(120).
           05  RENC-LINE-COUNT            PIC S9(9) COMP.
           05  RENC-CARGO-CLASS           PIC X(4).
           05  RENC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENC-COUNTRY-CODE          PIC X(2).
           05  RENC-PRIORITY              PIC S9(9) COMP.
           05  RENC-APPROVED-FLAG         PIC X.
           05  RENC-SETTLEMENT-DATE       PIC 9(8).
           05  RENC-SETTLEMENT-DATE-R REDEFINES RENC-SETTLEMENT-DATE.
               10  RENC-YYYY  PIC 9(4).
               10  RENC-MM    PIC 99.
               10  RENC-DD    PIC 99.
           05  RENC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENC-CREATED-BY            PIC X(12).
           05  RENC-FILLER          PIC X(21).
