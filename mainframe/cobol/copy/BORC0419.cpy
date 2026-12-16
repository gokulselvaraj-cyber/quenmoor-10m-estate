      * ==================================================================
      * COPYBOOK : BORC0419 - BALTIC CARGO BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORC0419.
           05  BORC-REC-TYPE        PIC X(2).
           05  BORC-BORDEREAU-NO          PIC X(12).
           05  BORC-CARGO-REF             PIC X(10).
           05  BORC-PRIORITY              PIC S9(9) COMP.
           05  BORC-REMARKS               PIC X(120).
           05  BORC-SETTLEMENT-DATE       PIC 9(8).
           05  BORC-SETTLEMENT-DATE-R REDEFINES BORC-SETTLEMENT-DATE.
               10  BORC-YYYY  PIC 9(4).
               10  BORC-MM    PIC 99.
               10  BORC-DD    PIC 99.
           05  BORC-UPDATED-TS            PIC X(26).
           05  BORC-QUANTITY              PIC S9(9) COMP.
           05  BORC-APPROVED-FLAG         PIC X.
           05  BORC-TREATY-REF            PIC X(12).
           05  BORC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORC-FILLER          PIC X(37).
