      * ==================================================================
      * COPYBOOK : INSR06WR - NORDIC1REINSURANCE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR06WR.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSURED-NO            PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(10).
           05  INSR-CREATED-BY            PIC X(12).
           05  INSR-PRIORITY              PIC S9(9) COMP.
           05  INSR-INSURED-NAME          PIC X(60).
           05  INSR-STATUS-CODE           PIC X(3).
           05  INSR-TREATY-REF            PIC X(12).
           05  INSR-REMARKS               PIC X(120).
           05  INSR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSR-PORT-OF-DISCHARGE     PIC X(5).
           05  INSR-BROKER-REF            PIC X(14).
           05  INSR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSR-CREATED-TS            PIC X(26).
           05  INSR-FILLER          PIC X(19).
