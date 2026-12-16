      * ==================================================================
      * COPYBOOK : RETH05TW - APAC1HULL RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETH05TW.
           05  RETH-REC-TYPE        PIC X(2).
           05  RETH-RETROCESSION-NO       PIC X(12).
           05  RETH-HULL-REF              PIC X(12).
           05  RETH-CONTACT-EMAIL         PIC X(80).
           05  RETH-UPDATED-TS            PIC X(26).
           05  RETH-REMARKS               PIC X(120).
           05  RETH-PERIL-CODE            PIC X(4).
           05  RETH-TREATY-REF            PIC X(12).
           05  RETH-SETTLEMENT-DATE       PIC 9(8).
           05  RETH-SETTLEMENT-DATE-R REDEFINES RETH-SETTLEMENT-DATE.
               10  RETH-YYYY  PIC 9(4).
               10  RETH-MM    PIC 99.
               10  RETH-DD    PIC 99.
           05  RETH-SURVEYOR-REF          PIC X(12).
           05  RETH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETH-EXPIRY-DATE           PIC 9(8).
           05  RETH-EXPIRY-DATE-R REDEFINES RETH-EXPIRY-DATE.
               10  RETH-YYYY  PIC 9(4).
               10  RETH-MM    PIC 99.
               10  RETH-DD    PIC 99.
           05  RETH-FILLER          PIC X(36).
