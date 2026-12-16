      * ==================================================================
      * COPYBOOK : DEPC02DX - NORDIC CARGO DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPC02DX.
           05  DEPC-REC-TYPE        PIC X(2).
           05  DEPC-DEPOT-NO              PIC X(12).
           05  DEPC-CARGO-REF             PIC X(10).
           05  DEPC-BROKER-REF            PIC X(14).
           05  DEPC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPC-PRIORITY              PIC S9(9) COMP.
           05  DEPC-EFFECTIVE-DATE        PIC 9(8).
           05  DEPC-EFFECTIVE-DATE-R REDEFINES DEPC-EFFECTIVE-DATE.
               10  DEPC-YYYY  PIC 9(4).
               10  DEPC-MM    PIC 99.
               10  DEPC-DD    PIC 99.
           05  DEPC-PERIL-CODE            PIC X(4).
           05  DEPC-QUANTITY              PIC S9(9) COMP.
           05  DEPC-TREATY-REF            PIC X(12).
           05  DEPC-SETTLEMENT-DATE       PIC 9(8).
           05  DEPC-SETTLEMENT-DATE-R REDEFINES DEPC-SETTLEMENT-DATE.
               10  DEPC-YYYY  PIC 9(4).
               10  DEPC-MM    PIC 99.
               10  DEPC-DD    PIC 99.
           05  DEPC-STATUS-CODE           PIC X(3).
           05  DEPC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPC-FILLER          PIC X(37).
