      * ==================================================================
      * COPYBOOK : CANB0566 - EMEA1BROKER CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANB0566.
           05  CANB-REC-TYPE        PIC X(2).
           05  CANB-CANCELLATION-NO       PIC X(12).
           05  CANB-BROKER-REF            PIC X(10).
           05  CANB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANB-INSURED-NAME          PIC X(60).
           05  CANB-STATUS-CODE           PIC X(3).
           05  CANB-PORT-OF-DISCHARGE     PIC X(5).
           05  CANB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANB-REMARKS               PIC X(120).
           05  CANB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANB-FILLER          PIC X(22).
