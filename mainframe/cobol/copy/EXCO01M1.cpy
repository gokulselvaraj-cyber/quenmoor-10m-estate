      * ==================================================================
      * COPYBOOK : EXCO01M1 - APAC OFFSHORE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO01M1.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCLUSION-NO          PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(10).
           05  EXCO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCO-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCO-CURRENCY-CODE         PIC X(3).
           05  EXCO-QUANTITY              PIC S9(9) COMP.
           05  EXCO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCO-STATUS-CODE           PIC X(3).
           05  EXCO-CREATED-TS            PIC X(26).
           05  EXCO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCO-BROKER-REF            PIC X(14).
           05  EXCO-REMARKS               PIC X(120).
           05  EXCO-CONTACT-EMAIL         PIC X(80).
           05  EXCO-FILLER          PIC X(17).
