      * ==================================================================
      * COPYBOOK : RESC05SV - APAC1CARGO RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESC05SV.
           05  RESC-REC-TYPE        PIC X(2).
           05  RESC-RESERVE-NO            PIC X(12).
           05  RESC-CARGO-REF             PIC X(12).
           05  RESC-STATUS-CODE           PIC X(3).
           05  RESC-BROKER-REF            PIC X(14).
           05  RESC-VESSEL-NAME           PIC X(40).
           05  RESC-SURVEYOR-REF          PIC X(12).
           05  RESC-EXPIRY-DATE           PIC 9(8).
           05  RESC-EXPIRY-DATE-R REDEFINES RESC-EXPIRY-DATE.
               10  RESC-YYYY  PIC 9(4).
               10  RESC-MM    PIC 99.
               10  RESC-DD    PIC 99.
           05  RESC-INSURED-NAME          PIC X(60).
           05  RESC-SETTLEMENT-DATE       PIC 9(8).
           05  RESC-SETTLEMENT-DATE-R REDEFINES RESC-SETTLEMENT-DATE.
               10  RESC-YYYY  PIC 9(4).
               10  RESC-MM    PIC 99.
               10  RESC-DD    PIC 99.
           05  RESC-REMARKS               PIC X(120).
           05  RESC-PORT-OF-DISCHARGE     PIC X(5).
           05  RESC-UPDATED-TS            PIC X(26).
           05  RESC-PRIORITY              PIC S9(9) COMP.
           05  RESC-VOYAGE-REF            PIC X(16).
           05  RESC-FILLER          PIC X(23).
