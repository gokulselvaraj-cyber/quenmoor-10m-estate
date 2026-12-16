      * ==================================================================
      * COPYBOOK : QUOP04L2 - LEVANT PROJECT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOP04L2.
           05  QUOP-REC-TYPE        PIC X(2).
           05  QUOP-QUOTE-NO              PIC X(12).
           05  QUOP-PROJECT-REF           PIC X(16).
           05  QUOP-UPDATED-TS            PIC X(26).
           05  QUOP-REMARKS               PIC X(120).
           05  QUOP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOP-EFFECTIVE-DATE        PIC 9(8).
           05  QUOP-EFFECTIVE-DATE-R REDEFINES QUOP-EFFECTIVE-DATE.
               10  QUOP-YYYY  PIC 9(4).
               10  QUOP-MM    PIC 99.
               10  QUOP-DD    PIC 99.
           05  QUOP-VOYAGE-REF            PIC X(16).
           05  QUOP-SETTLEMENT-DATE       PIC 9(8).
           05  QUOP-SETTLEMENT-DATE-R REDEFINES QUOP-SETTLEMENT-DATE.
               10  QUOP-YYYY  PIC 9(4).
               10  QUOP-MM    PIC 99.
               10  QUOP-DD    PIC 99.
           05  QUOP-BROKER-REF            PIC X(14).
           05  QUOP-CARGO-CLASS           PIC X(4).
           05  QUOP-FILLER          PIC X(30).
