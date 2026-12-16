      * ==================================================================
      * COPYBOOK : RETC02G8 - NORDIC CARGO RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETC02G8.
           05  RETC-REC-TYPE        PIC X(2).
           05  RETC-RETROCESSION-NO       PIC X(12).
           05  RETC-CARGO-REF             PIC X(10).
           05  RETC-TREATY-REF            PIC X(12).
           05  RETC-PORT-OF-DISCHARGE     PIC X(5).
           05  RETC-EXPIRY-DATE           PIC 9(8).
           05  RETC-EXPIRY-DATE-R REDEFINES RETC-EXPIRY-DATE.
               10  RETC-YYYY  PIC 9(4).
               10  RETC-MM    PIC 99.
               10  RETC-DD    PIC 99.
           05  RETC-SETTLEMENT-DATE       PIC 9(8).
           05  RETC-SETTLEMENT-DATE-R REDEFINES RETC-SETTLEMENT-DATE.
               10  RETC-YYYY  PIC 9(4).
               10  RETC-MM    PIC 99.
               10  RETC-DD    PIC 99.
           05  RETC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETC-COUNTRY-CODE          PIC X(2).
           05  RETC-UPDATED-TS            PIC X(26).
           05  RETC-FILLER          PIC X(24).
