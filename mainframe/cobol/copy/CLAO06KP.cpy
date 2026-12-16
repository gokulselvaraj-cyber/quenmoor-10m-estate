      * ==================================================================
      * COPYBOOK : CLAO06KP - AMER1OFFSHORE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO06KP.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAIM-NO              PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(10).
           05  CLAO-VOYAGE-REF            PIC X(16).
           05  CLAO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAO-CARGO-CLASS           PIC X(4).
           05  CLAO-UPDATED-TS            PIC X(26).
           05  CLAO-CONTACT-EMAIL         PIC X(80).
           05  CLAO-VESSEL-NAME           PIC X(40).
           05  CLAO-EFFECTIVE-DATE        PIC 9(8).
           05  CLAO-EFFECTIVE-DATE-R REDEFINES CLAO-EFFECTIVE-DATE.
               10  CLAO-YYYY  PIC 9(4).
               10  CLAO-MM    PIC 99.
               10  CLAO-DD    PIC 99.
           05  CLAO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAO-EXPIRY-DATE           PIC 9(8).
           05  CLAO-EXPIRY-DATE-R REDEFINES CLAO-EXPIRY-DATE.
               10  CLAO-YYYY  PIC 9(4).
               10  CLAO-MM    PIC 99.
               10  CLAO-DD    PIC 99.
           05  CLAO-SETTLEMENT-DATE       PIC 9(8).
           05  CLAO-SETTLEMENT-DATE-R REDEFINES CLAO-SETTLEMENT-DATE.
               10  CLAO-YYYY  PIC 9(4).
               10  CLAO-MM    PIC 99.
               10  CLAO-DD    PIC 99.
           05  CLAO-PERIL-CODE            PIC X(4).
           05  CLAO-FILLER          PIC X(17).
