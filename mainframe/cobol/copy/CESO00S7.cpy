      * ==================================================================
      * COPYBOOK : CESO00S7 - EMEA OFFSHORE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESO00S7.
           05  CESO-REC-TYPE        PIC X(2).
           05  CESO-CESSION-NO            PIC X(12).
           05  CESO-OFFSHORE-REF          PIC X(16).
           05  CESO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESO-SETTLEMENT-DATE       PIC 9(8).
           05  CESO-SETTLEMENT-DATE-R REDEFINES CESO-SETTLEMENT-DATE.
               10  CESO-YYYY  PIC 9(4).
               10  CESO-MM    PIC 99.
               10  CESO-DD    PIC 99.
           05  CESO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESO-SURVEYOR-REF          PIC X(12).
           05  CESO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESO-VESSEL-NAME           PIC X(40).
           05  CESO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESO-CREATED-BY            PIC X(12).
           05  CESO-EXPIRY-DATE           PIC 9(8).
           05  CESO-EXPIRY-DATE-R REDEFINES CESO-EXPIRY-DATE.
               10  CESO-YYYY  PIC 9(4).
               10  CESO-MM    PIC 99.
               10  CESO-DD    PIC 99.
           05  CESO-FILLER          PIC X(23).
