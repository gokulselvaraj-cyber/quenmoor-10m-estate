      * ==================================================================
      * COPYBOOK : EXCI07CP - IBERIA1INLAND EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI07CP.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCLUSION-NO          PIC X(12).
           05  EXCI-INLAND-REF            PIC X(12).
           05  EXCI-PRIORITY              PIC S9(9) COMP.
           05  EXCI-BROKER-REF            PIC X(14).
           05  EXCI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCI-VOYAGE-REF            PIC X(16).
           05  EXCI-CANCELLED-FLAG        PIC X.
           05  EXCI-CREATED-TS            PIC X(26).
           05  EXCI-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCI-UPDATED-TS            PIC X(26).
           05  EXCI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCI-INSURED-NAME          PIC X(60).
           05  EXCI-CONTACT-EMAIL         PIC X(80).
           05  EXCI-FILLER          PIC X(17).
