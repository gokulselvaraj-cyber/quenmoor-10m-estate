      * ==================================================================
      * COPYBOOK : VESR0481 - BALTIC REINSURANCE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESR0481.
           05  VESR-REC-TYPE        PIC X(2).
           05  VESR-VESSEL-NO             PIC X(12).
           05  VESR-REINSURANCE-REF       PIC X(16).
           05  VESR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VESR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESR-UPDATED-TS            PIC X(26).
           05  VESR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESR-VOYAGE-REF            PIC X(16).
           05  VESR-BROKER-REF            PIC X(14).
           05  VESR-PORT-OF-DISCHARGE     PIC X(5).
           05  VESR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESR-APPROVED-FLAG         PIC X.
           05  VESR-PERIL-CODE            PIC X(4).
           05  VESR-FILLER          PIC X(17).
