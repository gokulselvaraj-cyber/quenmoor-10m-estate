      * ==================================================================
      * COPYBOOK : RECM07EN - IBERIA1MARINE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM07EN.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECONCILIATION-NO     PIC X(12).
           05  RECM-MARINE-REF            PIC X(10).
           05  RECM-TREATY-REF            PIC X(12).
           05  RECM-UPDATED-TS            PIC X(26).
           05  RECM-VOYAGE-REF            PIC X(16).
           05  RECM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECM-APPROVED-FLAG         PIC X.
           05  RECM-VESSEL-NAME           PIC X(40).
           05  RECM-PERIL-CODE            PIC X(4).
           05  RECM-LINE-COUNT            PIC S9(9) COMP.
           05  RECM-PORT-OF-DISCHARGE     PIC X(5).
           05  RECM-CURRENCY-CODE         PIC X(3).
           05  RECM-CREATED-BY            PIC X(12).
           05  RECM-QUANTITY              PIC S9(9) COMP.
           05  RECM-FILLER          PIC X(39).
