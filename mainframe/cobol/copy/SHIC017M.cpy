      * ==================================================================
      * COPYBOOK : SHIC017M - APAC CARGO SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIC017M.
           05  SHIC-REC-TYPE        PIC X(2).
           05  SHIC-SHIPMENT-NO           PIC X(12).
           05  SHIC-CARGO-REF             PIC X(16).
           05  SHIC-SETTLEMENT-DATE       PIC 9(8).
           05  SHIC-SETTLEMENT-DATE-R REDEFINES SHIC-SETTLEMENT-DATE.
               10  SHIC-YYYY  PIC 9(4).
               10  SHIC-MM    PIC 99.
               10  SHIC-DD    PIC 99.
           05  SHIC-CURRENCY-CODE         PIC X(3).
           05  SHIC-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIC-INSURED-NAME          PIC X(60).
           05  SHIC-QUANTITY              PIC S9(9) COMP.
           05  SHIC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIC-EFFECTIVE-DATE        PIC 9(8).
           05  SHIC-EFFECTIVE-DATE-R REDEFINES SHIC-EFFECTIVE-DATE.
               10  SHIC-YYYY  PIC 9(4).
               10  SHIC-MM    PIC 99.
               10  SHIC-DD    PIC 99.
           05  SHIC-BROKER-REF            PIC X(14).
           05  SHIC-VOYAGE-REF            PIC X(16).
           05  SHIC-UPDATED-TS            PIC X(26).
           05  SHIC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIC-FILLER          PIC X(26).
