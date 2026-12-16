      * ==================================================================
      * COPYBOOK : HOLC06QN - NORDIC1CARGO HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLC06QN.
           05  HOLC-REC-TYPE        PIC X(2).
           05  HOLC-HOLD-NO               PIC X(12).
           05  HOLC-CARGO-REF             PIC X(12).
           05  HOLC-PERIL-CODE            PIC X(4).
           05  HOLC-STATUS-CODE           PIC X(3).
           05  HOLC-QUANTITY              PIC S9(9) COMP.
           05  HOLC-INSURED-NAME          PIC X(60).
           05  HOLC-CURRENCY-CODE         PIC X(3).
           05  HOLC-BROKER-REF            PIC X(14).
           05  HOLC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLC-CANCELLED-FLAG        PIC X.
           05  HOLC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLC-UPDATED-TS            PIC X(26).
           05  HOLC-PRIORITY              PIC S9(9) COMP.
           05  HOLC-EXPIRY-DATE           PIC 9(8).
           05  HOLC-EXPIRY-DATE-R REDEFINES HOLC-EXPIRY-DATE.
               10  HOLC-YYYY  PIC 9(4).
               10  HOLC-MM    PIC 99.
               10  HOLC-DD    PIC 99.
           05  HOLC-FILLER          PIC X(39).
