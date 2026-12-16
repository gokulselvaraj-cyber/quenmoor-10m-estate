      * ==================================================================
      * COPYBOOK : ADJL07ZQ - GULF1LIABILITY ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJL07ZQ.
           05  ADJL-REC-TYPE        PIC X(2).
           05  ADJL-ADJUSTER-NO           PIC X(12).
           05  ADJL-LIABILITY-REF         PIC X(12).
           05  ADJL-EXPIRY-DATE           PIC 9(8).
           05  ADJL-EXPIRY-DATE-R REDEFINES ADJL-EXPIRY-DATE.
               10  ADJL-YYYY  PIC 9(4).
               10  ADJL-MM    PIC 99.
               10  ADJL-DD    PIC 99.
           05  ADJL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJL-CARGO-CLASS           PIC X(4).
           05  ADJL-CANCELLED-FLAG        PIC X.
           05  ADJL-UPDATED-TS            PIC X(26).
           05  ADJL-INSURED-NAME          PIC X(60).
           05  ADJL-VOYAGE-REF            PIC X(16).
           05  ADJL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJL-STATUS-CODE           PIC X(3).
           05  ADJL-FILLER          PIC X(30).
