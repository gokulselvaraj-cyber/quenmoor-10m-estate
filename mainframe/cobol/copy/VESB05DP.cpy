      * ==================================================================
      * COPYBOOK : VESB05DP - EMEA1BROKER VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESB05DP.
           05  VESB-REC-TYPE        PIC X(2).
           05  VESB-VESSEL-NO             PIC X(12).
           05  VESB-BROKER-REF            PIC X(12).
           05  VESB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESB-TREATY-REF            PIC X(12).
           05  VESB-CREATED-TS            PIC X(26).
           05  VESB-PORT-OF-DISCHARGE     PIC X(5).
           05  VESB-UPDATED-TS            PIC X(26).
           05  VESB-STATUS-CODE           PIC X(3).
           05  VESB-CREATED-BY            PIC X(12).
           05  VESB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESB-VOYAGE-REF            PIC X(16).
           05  VESB-QUANTITY              PIC S9(9) COMP.
           05  VESB-FILLER          PIC X(29).
