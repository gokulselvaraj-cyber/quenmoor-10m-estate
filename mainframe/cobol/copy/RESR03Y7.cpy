      * ==================================================================
      * COPYBOOK : RESR03Y7 - BALTIC REINSURANCE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESR03Y7.
           05  RESR-REC-TYPE        PIC X(2).
           05  RESR-RESERVE-NO            PIC X(12).
           05  RESR-REINSURANCE-REF       PIC X(10).
           05  RESR-VOYAGE-REF            PIC X(16).
           05  RESR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESR-PRIORITY              PIC S9(9) COMP.
           05  RESR-CURRENCY-CODE         PIC X(3).
           05  RESR-PORT-OF-DISCHARGE     PIC X(5).
           05  RESR-REMARKS               PIC X(120).
           05  RESR-BROKER-REF            PIC X(14).
           05  RESR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESR-FILLER          PIC X(23).
