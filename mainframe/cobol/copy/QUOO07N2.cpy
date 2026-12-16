      * ==================================================================
      * COPYBOOK : QUOO07N2 - IBERIA1OFFSHORE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOO07N2.
           05  QUOO-REC-TYPE        PIC X(2).
           05  QUOO-QUOTE-NO              PIC X(12).
           05  QUOO-OFFSHORE-REF          PIC X(12).
           05  QUOO-CREATED-BY            PIC X(12).
           05  QUOO-CARGO-CLASS           PIC X(4).
           05  QUOO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOO-SETTLEMENT-DATE       PIC 9(8).
           05  QUOO-SETTLEMENT-DATE-R REDEFINES QUOO-SETTLEMENT-DATE.
               10  QUOO-YYYY  PIC 9(4).
               10  QUOO-MM    PIC 99.
               10  QUOO-DD    PIC 99.
           05  QUOO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOO-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOO-STATUS-CODE           PIC X(3).
           05  QUOO-CREATED-TS            PIC X(26).
           05  QUOO-FILLER          PIC X(30).
