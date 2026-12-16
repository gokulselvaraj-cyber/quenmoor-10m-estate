      * ==================================================================
      * COPYBOOK : QUOO0872 - GULF1OFFSHORE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOO0872.
           05  QUOO-REC-TYPE        PIC X(2).
           05  QUOO-QUOTE-NO              PIC X(12).
           05  QUOO-OFFSHORE-REF          PIC X(12).
           05  QUOO-BROKER-REF            PIC X(14).
           05  QUOO-LIEN-FLAG             PIC X.
           05  QUOO-UPDATED-TS            PIC X(26).
           05  QUOO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOO-APPROVED-FLAG         PIC X.
           05  QUOO-REMARKS               PIC X(120).
           05  QUOO-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOO-VOYAGE-REF            PIC X(16).
           05  QUOO-CARGO-CLASS           PIC X(4).
           05  QUOO-TREATY-REF            PIC X(12).
           05  QUOO-SETTLEMENT-DATE       PIC 9(8).
           05  QUOO-SETTLEMENT-DATE-R REDEFINES QUOO-SETTLEMENT-DATE.
               10  QUOO-YYYY  PIC 9(4).
               10  QUOO-MM    PIC 99.
               10  QUOO-DD    PIC 99.
           05  QUOO-FILLER          PIC X(30).
