      * ==================================================================
      * COPYBOOK : ALLC018Y - APAC CARGO ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLC018Y.
           05  ALLC-REC-TYPE        PIC X(2).
           05  ALLC-ALLOCATION-NO         PIC X(12).
           05  ALLC-CARGO-REF             PIC X(10).
           05  ALLC-CREATED-TS            PIC X(26).
           05  ALLC-SURVEYOR-REF          PIC X(12).
           05  ALLC-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLC-EXPIRY-DATE           PIC 9(8).
           05  ALLC-EXPIRY-DATE-R REDEFINES ALLC-EXPIRY-DATE.
               10  ALLC-YYYY  PIC 9(4).
               10  ALLC-MM    PIC 99.
               10  ALLC-DD    PIC 99.
           05  ALLC-VESSEL-NAME           PIC X(40).
           05  ALLC-CURRENCY-CODE         PIC X(3).
           05  ALLC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLC-FILLER          PIC X(26).
