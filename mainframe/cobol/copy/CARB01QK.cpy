      * ==================================================================
      * COPYBOOK : CARB01QK - AMER BROKER CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARB01QK.
           05  CARB-REC-TYPE        PIC X(2).
           05  CARB-CARRIER-NO            PIC X(12).
           05  CARB-BROKER-REF            PIC X(12).
           05  CARB-CREATED-TS            PIC X(26).
           05  CARB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARB-APPROVED-FLAG         PIC X.
           05  CARB-VOYAGE-REF            PIC X(16).
           05  CARB-CURRENCY-CODE         PIC X(3).
           05  CARB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARB-VESSEL-NAME           PIC X(40).
           05  CARB-STATUS-CODE           PIC X(3).
           05  CARB-FILLER          PIC X(36).
