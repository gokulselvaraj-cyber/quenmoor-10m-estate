      * ==================================================================
      * COPYBOOK : RETH045W - BALTIC HULL RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETH045W.
           05  RETH-REC-TYPE        PIC X(2).
           05  RETH-RETROCESSION-NO       PIC X(12).
           05  RETH-HULL-REF              PIC X(10).
           05  RETH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETH-COUNTRY-CODE          PIC X(2).
           05  RETH-CREATED-TS            PIC X(26).
           05  RETH-CURRENCY-CODE         PIC X(3).
           05  RETH-PERIL-CODE            PIC X(4).
           05  RETH-SURVEYOR-REF          PIC X(12).
           05  RETH-CARGO-CLASS           PIC X(4).
           05  RETH-BROKER-REF            PIC X(14).
           05  RETH-APPROVED-FLAG         PIC X.
           05  RETH-PORT-OF-DISCHARGE     PIC X(5).
           05  RETH-TREATY-REF            PIC X(12).
           05  RETH-VOYAGE-REF            PIC X(16).
           05  RETH-FILLER          PIC X(36).
