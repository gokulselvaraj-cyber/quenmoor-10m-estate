      * ==================================================================
      * COPYBOOK : PORO04BE - BALTIC OFFSHORE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORO04BE.
           05  PORO-REC-TYPE        PIC X(2).
           05  PORO-PORT-NO               PIC X(12).
           05  PORO-OFFSHORE-REF          PIC X(16).
           05  PORO-CREATED-TS            PIC X(26).
           05  PORO-PORT-OF-LOADING       PIC X(5).
           05  PORO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORO-UPDATED-TS            PIC X(26).
           05  PORO-CREATED-BY            PIC X(12).
           05  PORO-CARGO-CLASS           PIC X(4).
           05  PORO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORO-BROKER-REF            PIC X(14).
           05  PORO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORO-TREATY-REF            PIC X(12).
           05  PORO-FILLER          PIC X(18).
