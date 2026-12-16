      * ==================================================================
      * COPYBOOK : INSC067Y - AMER1CARGO INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC067Y.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSPECTION-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(10).
           05  INSC-EXPIRY-DATE           PIC 9(8).
           05  INSC-EXPIRY-DATE-R REDEFINES INSC-EXPIRY-DATE.
               10  INSC-YYYY  PIC 9(4).
               10  INSC-MM    PIC 99.
               10  INSC-DD    PIC 99.
           05  INSC-VESSEL-NAME           PIC X(40).
           05  INSC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSC-CARGO-CLASS           PIC X(4).
           05  INSC-UPDATED-TS            PIC X(26).
           05  INSC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSC-CANCELLED-FLAG        PIC X.
           05  INSC-TREATY-REF            PIC X(12).
           05  INSC-FILLER          PIC X(38).
