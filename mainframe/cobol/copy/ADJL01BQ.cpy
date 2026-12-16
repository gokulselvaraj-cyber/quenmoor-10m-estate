      * ==================================================================
      * COPYBOOK : ADJL01BQ - APAC LIABILITY ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJL01BQ.
           05  ADJL-REC-TYPE        PIC X(2).
           05  ADJL-ADJUSTER-NO           PIC X(12).
           05  ADJL-LIABILITY-REF         PIC X(16).
           05  ADJL-SETTLEMENT-DATE       PIC 9(8).
           05  ADJL-SETTLEMENT-DATE-R REDEFINES ADJL-SETTLEMENT-DATE.
               10  ADJL-YYYY  PIC 9(4).
               10  ADJL-MM    PIC 99.
               10  ADJL-DD    PIC 99.
           05  ADJL-REMARKS               PIC X(120).
           05  ADJL-LIEN-FLAG             PIC X.
           05  ADJL-EXPIRY-DATE           PIC 9(8).
           05  ADJL-EXPIRY-DATE-R REDEFINES ADJL-EXPIRY-DATE.
               10  ADJL-YYYY  PIC 9(4).
               10  ADJL-MM    PIC 99.
               10  ADJL-DD    PIC 99.
           05  ADJL-QUANTITY              PIC S9(9) COMP.
           05  ADJL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJL-TREATY-REF            PIC X(12).
           05  ADJL-CARGO-CLASS           PIC X(4).
           05  ADJL-CURRENCY-CODE         PIC X(3).
           05  ADJL-FILLER          PIC X(30).
