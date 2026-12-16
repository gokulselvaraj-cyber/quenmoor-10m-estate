      * ==================================================================
      * COPYBOOK : SURR0574 - EMEA1REINSURANCE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURR0574.
           05  SURR-REC-TYPE        PIC X(2).
           05  SURR-SURVEYOR-NO           PIC X(12).
           05  SURR-REINSURANCE-REF       PIC X(16).
           05  SURR-EFFECTIVE-DATE        PIC 9(8).
           05  SURR-EFFECTIVE-DATE-R REDEFINES SURR-EFFECTIVE-DATE.
               10  SURR-YYYY  PIC 9(4).
               10  SURR-MM    PIC 99.
               10  SURR-DD    PIC 99.
           05  SURR-EXPIRY-DATE           PIC 9(8).
           05  SURR-EXPIRY-DATE-R REDEFINES SURR-EXPIRY-DATE.
               10  SURR-YYYY  PIC 9(4).
               10  SURR-MM    PIC 99.
               10  SURR-DD    PIC 99.
           05  SURR-UPDATED-TS            PIC X(26).
           05  SURR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURR-PORT-OF-DISCHARGE     PIC X(5).
           05  SURR-CARGO-CLASS           PIC X(4).
           05  SURR-VOYAGE-REF            PIC X(16).
           05  SURR-CANCELLED-FLAG        PIC X.
           05  SURR-FILLER          PIC X(32).
