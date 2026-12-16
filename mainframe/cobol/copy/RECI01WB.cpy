      * ==================================================================
      * COPYBOOK : RECI01WB - AMER INLAND RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI01WB.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECONCILIATION-NO     PIC X(12).
           05  RECI-INLAND-REF            PIC X(12).
           05  RECI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECI-VOYAGE-REF            PIC X(16).
           05  RECI-INSURED-NAME          PIC X(60).
           05  RECI-PORT-OF-DISCHARGE     PIC X(5).
           05  RECI-VESSEL-NAME           PIC X(40).
           05  RECI-SURVEYOR-REF          PIC X(12).
           05  RECI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECI-CANCELLED-FLAG        PIC X.
           05  RECI-TREATY-REF            PIC X(12).
           05  RECI-UPDATED-TS            PIC X(26).
           05  RECI-FILLER          PIC X(27).
