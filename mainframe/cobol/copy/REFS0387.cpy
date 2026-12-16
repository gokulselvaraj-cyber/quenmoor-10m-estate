      * ==================================================================
      * COPYBOOK : REFS0387 - IBERIA STORAGE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFS0387.
           05  REFS-REC-TYPE        PIC X(2).
           05  REFS-REFERRAL-NO           PIC X(12).
           05  REFS-STORAGE-REF           PIC X(10).
           05  REFS-PRIORITY              PIC S9(9) COMP.
           05  REFS-BROKER-REF            PIC X(14).
           05  REFS-SURVEYOR-REF          PIC X(12).
           05  REFS-PORT-OF-DISCHARGE     PIC X(5).
           05  REFS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFS-UPDATED-TS            PIC X(26).
           05  REFS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFS-CARGO-CLASS           PIC X(4).
           05  REFS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFS-PERIL-CODE            PIC X(4).
           05  REFS-FILLER          PIC X(23).
