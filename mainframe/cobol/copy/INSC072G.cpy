      * ==================================================================
      * COPYBOOK : INSC072G - NORDIC1CARGO INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC072G.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSTALMENT-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(12).
           05  INSC-CREATED-TS            PIC X(26).
           05  INSC-SETTLEMENT-DATE       PIC 9(8).
           05  INSC-SETTLEMENT-DATE-R REDEFINES INSC-SETTLEMENT-DATE.
               10  INSC-YYYY  PIC 9(4).
               10  INSC-MM    PIC 99.
               10  INSC-DD    PIC 99.
           05  INSC-UPDATED-TS            PIC X(26).
           05  INSC-PRIORITY              PIC S9(9) COMP.
           05  INSC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSC-REMARKS               PIC X(120).
           05  INSC-BROKER-REF            PIC X(14).
           05  INSC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSC-LIEN-FLAG             PIC X.
           05  INSC-FILLER          PIC X(32).
