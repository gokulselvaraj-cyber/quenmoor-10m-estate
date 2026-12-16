      * ==================================================================
      * COPYBOOK : STAH0089 - HULL STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAH0089.
           05  STAH-REC-TYPE        PIC X(2).
           05  STAH-STATEMENT-NO          PIC X(12).
           05  STAH-HULL-REF              PIC X(12).
           05  STAH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAH-CREATED-BY            PIC X(12).
           05  STAH-PORT-OF-DISCHARGE     PIC X(5).
           05  STAH-TREATY-REF            PIC X(12).
           05  STAH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAH-VESSEL-NAME           PIC X(40).
           05  STAH-CREATED-TS            PIC X(26).
           05  STAH-COUNTRY-CODE          PIC X(2).
           05  STAH-CARGO-CLASS           PIC X(4).
           05  STAH-FILLER          PIC X(25).
