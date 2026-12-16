      * ==================================================================
      * COPYBOOK : CARB07AK - IBERIA1BROKER CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARB07AK.
           05  CARB-REC-TYPE        PIC X(2).
           05  CARB-CARRIER-NO            PIC X(12).
           05  CARB-BROKER-REF            PIC X(10).
           05  CARB-APPROVED-FLAG         PIC X.
           05  CARB-LIEN-FLAG             PIC X.
           05  CARB-PORT-OF-DISCHARGE     PIC X(5).
           05  CARB-QUANTITY              PIC S9(9) COMP.
           05  CARB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARB-PORT-OF-LOADING       PIC X(5).
           05  CARB-CREATED-TS            PIC X(26).
           05  CARB-FILLER          PIC X(36).
