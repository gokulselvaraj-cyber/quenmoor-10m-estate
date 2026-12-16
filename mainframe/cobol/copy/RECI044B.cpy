      * ==================================================================
      * COPYBOOK : RECI044B - BALTIC INLAND RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI044B.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECONCILIATION-NO     PIC X(12).
           05  RECI-INLAND-REF            PIC X(10).
           05  RECI-VOYAGE-REF            PIC X(16).
           05  RECI-CURRENCY-CODE         PIC X(3).
           05  RECI-TREATY-REF            PIC X(12).
           05  RECI-STATUS-CODE           PIC X(3).
           05  RECI-VESSEL-NAME           PIC X(40).
           05  RECI-CREATED-BY            PIC X(12).
           05  RECI-PORT-OF-DISCHARGE     PIC X(5).
           05  RECI-INSURED-NAME          PIC X(60).
           05  RECI-FILLER          PIC X(27).
