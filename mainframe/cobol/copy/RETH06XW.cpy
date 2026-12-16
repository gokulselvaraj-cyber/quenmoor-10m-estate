      * ==================================================================
      * COPYBOOK : RETH06XW - NORDIC1HULL RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETH06XW.
           05  RETH-REC-TYPE        PIC X(2).
           05  RETH-RETROCESSION-NO       PIC X(12).
           05  RETH-HULL-REF              PIC X(10).
           05  RETH-PERIL-CODE            PIC X(4).
           05  RETH-SETTLEMENT-DATE       PIC 9(8).
           05  RETH-SETTLEMENT-DATE-R REDEFINES RETH-SETTLEMENT-DATE.
               10  RETH-YYYY  PIC 9(4).
               10  RETH-MM    PIC 99.
               10  RETH-DD    PIC 99.
           05  RETH-PORT-OF-DISCHARGE     PIC X(5).
           05  RETH-CARGO-CLASS           PIC X(4).
           05  RETH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETH-EXPIRY-DATE           PIC 9(8).
           05  RETH-EXPIRY-DATE-R REDEFINES RETH-EXPIRY-DATE.
               10  RETH-YYYY  PIC 9(4).
               10  RETH-MM    PIC 99.
               10  RETH-DD    PIC 99.
           05  RETH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETH-CONTACT-EMAIL         PIC X(80).
           05  RETH-FILLER          PIC X(36).
