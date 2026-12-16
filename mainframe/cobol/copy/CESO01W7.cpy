      * ==================================================================
      * COPYBOOK : CESO01W7 - AMER OFFSHORE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESO01W7.
           05  CESO-REC-TYPE        PIC X(2).
           05  CESO-CESSION-NO            PIC X(12).
           05  CESO-OFFSHORE-REF          PIC X(12).
           05  CESO-CARGO-CLASS           PIC X(4).
           05  CESO-CONTACT-EMAIL         PIC X(80).
           05  CESO-EXPIRY-DATE           PIC 9(8).
           05  CESO-EXPIRY-DATE-R REDEFINES CESO-EXPIRY-DATE.
               10  CESO-YYYY  PIC 9(4).
               10  CESO-MM    PIC 99.
               10  CESO-DD    PIC 99.
           05  CESO-STATUS-CODE           PIC X(3).
           05  CESO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESO-EFFECTIVE-DATE        PIC 9(8).
           05  CESO-EFFECTIVE-DATE-R REDEFINES CESO-EFFECTIVE-DATE.
               10  CESO-YYYY  PIC 9(4).
               10  CESO-MM    PIC 99.
               10  CESO-DD    PIC 99.
           05  CESO-CREATED-BY            PIC X(12).
           05  CESO-UPDATED-TS            PIC X(26).
           05  CESO-PORT-OF-DISCHARGE     PIC X(5).
           05  CESO-BROKER-REF            PIC X(14).
           05  CESO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESO-FILLER          PIC X(23).
