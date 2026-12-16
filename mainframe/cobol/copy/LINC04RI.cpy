      * ==================================================================
      * COPYBOOK : LINC04RI - LEVANT CARGO LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINC04RI.
           05  LINC-REC-TYPE        PIC X(2).
           05  LINC-LINESLIP-NO           PIC X(12).
           05  LINC-CARGO-REF             PIC X(10).
           05  LINC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINC-SURVEYOR-REF          PIC X(12).
           05  LINC-CREATED-TS            PIC X(26).
           05  LINC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINC-PERIL-CODE            PIC X(4).
           05  LINC-INSURED-NAME          PIC X(60).
           05  LINC-QUANTITY              PIC S9(9) COMP.
           05  LINC-SETTLEMENT-DATE       PIC 9(8).
           05  LINC-SETTLEMENT-DATE-R REDEFINES LINC-SETTLEMENT-DATE.
               10  LINC-YYYY  PIC 9(4).
               10  LINC-MM    PIC 99.
               10  LINC-DD    PIC 99.
           05  LINC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINC-FILLER          PIC X(22).
