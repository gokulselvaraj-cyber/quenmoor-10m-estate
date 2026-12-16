      * ==================================================================
      * COPYBOOK : VOYC000C - CARGO VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYC000C.
           05  VOYC-REC-TYPE        PIC X(2).
           05  VOYC-VOYAGE-NO             PIC X(12).
           05  VOYC-CARGO-REF             PIC X(12).
           05  VOYC-CREATED-BY            PIC X(12).
           05  VOYC-APPROVED-FLAG         PIC X.
           05  VOYC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYC-LINE-COUNT            PIC S9(9) COMP.
           05  VOYC-CREATED-TS            PIC X(26).
           05  VOYC-SETTLEMENT-DATE       PIC 9(8).
           05  VOYC-SETTLEMENT-DATE-R REDEFINES VOYC-SETTLEMENT-DATE.
               10  VOYC-YYYY  PIC 9(4).
               10  VOYC-MM    PIC 99.
               10  VOYC-DD    PIC 99.
           05  VOYC-REMARKS               PIC X(120).
           05  VOYC-EFFECTIVE-DATE        PIC 9(8).
           05  VOYC-EFFECTIVE-DATE-R REDEFINES VOYC-EFFECTIVE-DATE.
               10  VOYC-YYYY  PIC 9(4).
               10  VOYC-MM    PIC 99.
               10  VOYC-DD    PIC 99.
           05  VOYC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYC-PERIL-CODE            PIC X(4).
           05  VOYC-FILLER          PIC X(28).
