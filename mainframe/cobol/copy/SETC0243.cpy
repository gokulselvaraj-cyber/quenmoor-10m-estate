      * ==================================================================
      * COPYBOOK : SETC0243 - AMER CARGO SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETC0243.
           05  SETC-REC-TYPE        PIC X(2).
           05  SETC-SETTLEMENT-NO         PIC X(12).
           05  SETC-CARGO-REF             PIC X(16).
           05  SETC-COUNTRY-CODE          PIC X(2).
           05  SETC-REMARKS               PIC X(120).
           05  SETC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETC-CANCELLED-FLAG        PIC X.
           05  SETC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETC-SURVEYOR-REF          PIC X(12).
           05  SETC-PORT-OF-DISCHARGE     PIC X(5).
           05  SETC-APPROVED-FLAG         PIC X.
           05  SETC-BROKER-REF            PIC X(14).
           05  SETC-CREATED-TS            PIC X(26).
           05  SETC-FILLER          PIC X(19).
