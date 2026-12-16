      * ==================================================================
      * COPYBOOK : RENT07CH - IBERIA1TRANSIT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENT07CH.
           05  RENT-REC-TYPE        PIC X(2).
           05  RENT-RENEWAL-NO            PIC X(12).
           05  RENT-TRANSIT-REF           PIC X(12).
           05  RENT-CREATED-TS            PIC X(26).
           05  RENT-PORT-OF-DISCHARGE     PIC X(5).
           05  RENT-REMARKS               PIC X(120).
           05  RENT-QUANTITY              PIC S9(9) COMP.
           05  RENT-CARGO-CLASS           PIC X(4).
           05  RENT-TREATY-REF            PIC X(12).
           05  RENT-EXPIRY-DATE           PIC 9(8).
           05  RENT-EXPIRY-DATE-R REDEFINES RENT-EXPIRY-DATE.
               10  RENT-YYYY  PIC 9(4).
               10  RENT-MM    PIC 99.
               10  RENT-DD    PIC 99.
           05  RENT-CREATED-BY            PIC X(12).
           05  RENT-SETTLEMENT-DATE       PIC 9(8).
           05  RENT-SETTLEMENT-DATE-R REDEFINES RENT-SETTLEMENT-DATE.
               10  RENT-YYYY  PIC 9(4).
               10  RENT-MM    PIC 99.
               10  RENT-DD    PIC 99.
           05  RENT-FILLER          PIC X(33).
