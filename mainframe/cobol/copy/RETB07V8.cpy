      * ==================================================================
      * COPYBOOK : RETB07V8 - GULF1BROKER RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETB07V8.
           05  RETB-REC-TYPE        PIC X(2).
           05  RETB-RETROCESSION-NO       PIC X(12).
           05  RETB-BROKER-REF            PIC X(16).
           05  RETB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETB-PORT-OF-DISCHARGE     PIC X(5).
           05  RETB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETB-CREATED-TS            PIC X(26).
           05  RETB-REMARKS               PIC X(120).
           05  RETB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETB-UPDATED-TS            PIC X(26).
           05  RETB-LINE-COUNT            PIC S9(9) COMP.
           05  RETB-CURRENCY-CODE         PIC X(3).
           05  RETB-FILLER          PIC X(36).
