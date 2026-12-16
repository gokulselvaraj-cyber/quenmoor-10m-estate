      * ==================================================================
      * COPYBOOK : RESR05M7 - APAC1REINSURANCE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESR05M7.
           05  RESR-REC-TYPE        PIC X(2).
           05  RESR-RESERVE-NO            PIC X(12).
           05  RESR-REINSURANCE-REF       PIC X(10).
           05  RESR-UPDATED-TS            PIC X(26).
           05  RESR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESR-PORT-OF-DISCHARGE     PIC X(5).
           05  RESR-VOYAGE-REF            PIC X(16).
           05  RESR-LINE-COUNT            PIC S9(9) COMP.
           05  RESR-PERIL-CODE            PIC X(4).
           05  RESR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESR-BROKER-REF            PIC X(14).
           05  RESR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESR-CONTACT-EMAIL         PIC X(80).
           05  RESR-FILLER          PIC X(23).
