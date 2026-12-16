      * ==================================================================
      * COPYBOOK : PREL07A5 - IBERIA1LIABILITY PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREL07A5.
           05  PREL-REC-TYPE        PIC X(2).
           05  PREL-PREMIUM-NO            PIC X(12).
           05  PREL-LIABILITY-REF         PIC X(12).
           05  PREL-PORT-OF-DISCHARGE     PIC X(5).
           05  PREL-VOYAGE-REF            PIC X(16).
           05  PREL-APPROVED-FLAG         PIC X.
           05  PREL-EXPIRY-DATE           PIC 9(8).
           05  PREL-EXPIRY-DATE-R REDEFINES PREL-EXPIRY-DATE.
               10  PREL-YYYY  PIC 9(4).
               10  PREL-MM    PIC 99.
               10  PREL-DD    PIC 99.
           05  PREL-SETTLEMENT-DATE       PIC 9(8).
           05  PREL-SETTLEMENT-DATE-R REDEFINES PREL-SETTLEMENT-DATE.
               10  PREL-YYYY  PIC 9(4).
               10  PREL-MM    PIC 99.
               10  PREL-DD    PIC 99.
           05  PREL-CARGO-CLASS           PIC X(4).
           05  PREL-PRIORITY              PIC S9(9) COMP.
           05  PREL-FILLER          PIC X(21).
