      * ==================================================================
      * COPYBOOK : RETH07HW - IBERIA1HULL RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETH07HW.
           05  RETH-REC-TYPE        PIC X(2).
           05  RETH-RETROCESSION-NO       PIC X(12).
           05  RETH-HULL-REF              PIC X(10).
           05  RETH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETH-UPDATED-TS            PIC X(26).
           05  RETH-INSURED-NAME          PIC X(60).
           05  RETH-CURRENCY-CODE         PIC X(3).
           05  RETH-EXPIRY-DATE           PIC 9(8).
           05  RETH-EXPIRY-DATE-R REDEFINES RETH-EXPIRY-DATE.
               10  RETH-YYYY  PIC 9(4).
               10  RETH-MM    PIC 99.
               10  RETH-DD    PIC 99.
           05  RETH-VOYAGE-REF            PIC X(16).
           05  RETH-FILLER          PIC X(36).
