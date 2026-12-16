      * ==================================================================
      * COPYBOOK : CANS05HU - EMEA1STORAGE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANS05HU.
           05  CANS-REC-TYPE        PIC X(2).
           05  CANS-CANCELLATION-NO       PIC X(12).
           05  CANS-STORAGE-REF           PIC X(16).
           05  CANS-EFFECTIVE-DATE        PIC 9(8).
           05  CANS-EFFECTIVE-DATE-R REDEFINES CANS-EFFECTIVE-DATE.
               10  CANS-YYYY  PIC 9(4).
               10  CANS-MM    PIC 99.
               10  CANS-DD    PIC 99.
           05  CANS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANS-QUANTITY              PIC S9(9) COMP.
           05  CANS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANS-CARGO-CLASS           PIC X(4).
           05  CANS-UPDATED-TS            PIC X(26).
           05  CANS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANS-CONTACT-EMAIL         PIC X(80).
           05  CANS-PORT-OF-DISCHARGE     PIC X(5).
           05  CANS-REMARKS               PIC X(120).
           05  CANS-VOYAGE-REF            PIC X(16).
           05  CANS-CANCELLED-FLAG        PIC X.
           05  CANS-FILLER          PIC X(34).
