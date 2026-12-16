      * ==================================================================
      * COPYBOOK : RETH03LW - GULF HULL RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETH03LW.
           05  RETH-REC-TYPE        PIC X(2).
           05  RETH-RETROCESSION-NO       PIC X(12).
           05  RETH-HULL-REF              PIC X(16).
           05  RETH-CANCELLED-FLAG        PIC X.
           05  RETH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETH-INSURED-NAME          PIC X(60).
           05  RETH-PRIORITY              PIC S9(9) COMP.
           05  RETH-UPDATED-TS            PIC X(26).
           05  RETH-QUANTITY              PIC S9(9) COMP.
           05  RETH-PERIL-CODE            PIC X(4).
           05  RETH-CREATED-BY            PIC X(12).
           05  RETH-CURRENCY-CODE         PIC X(3).
           05  RETH-FILLER          PIC X(36).
