      * ==================================================================
      * COPYBOOK : CARB06QK - NORDIC1BROKER CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARB06QK.
           05  CARB-REC-TYPE        PIC X(2).
           05  CARB-CARRIER-NO            PIC X(12).
           05  CARB-BROKER-REF            PIC X(10).
           05  CARB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARB-VOYAGE-REF            PIC X(16).
           05  CARB-PERIL-CODE            PIC X(4).
           05  CARB-CURRENCY-CODE         PIC X(3).
           05  CARB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARB-INSURED-NAME          PIC X(60).
           05  CARB-CONTACT-EMAIL         PIC X(80).
           05  CARB-TREATY-REF            PIC X(12).
           05  CARB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARB-UPDATED-TS            PIC X(26).
           05  CARB-APPROVED-FLAG         PIC X.
           05  CARB-FILLER          PIC X(36).
