      * ==================================================================
      * COPYBOOK : VESO0751 - NORDIC1OFFSHORE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESO0751.
           05  VESO-REC-TYPE        PIC X(2).
           05  VESO-VESSEL-NO             PIC X(12).
           05  VESO-OFFSHORE-REF          PIC X(10).
           05  VESO-VOYAGE-REF            PIC X(16).
           05  VESO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESO-COUNTRY-CODE          PIC X(2).
           05  VESO-CREATED-TS            PIC X(26).
           05  VESO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESO-SURVEYOR-REF          PIC X(12).
           05  VESO-SETTLEMENT-DATE       PIC 9(8).
           05  VESO-SETTLEMENT-DATE-R REDEFINES VESO-SETTLEMENT-DATE.
               10  VESO-YYYY  PIC 9(4).
               10  VESO-MM    PIC 99.
               10  VESO-DD    PIC 99.
           05  VESO-CARGO-CLASS           PIC X(4).
           05  VESO-PORT-OF-DISCHARGE     PIC X(5).
           05  VESO-QUANTITY              PIC S9(9) COMP.
           05  VESO-FILLER          PIC X(29).
