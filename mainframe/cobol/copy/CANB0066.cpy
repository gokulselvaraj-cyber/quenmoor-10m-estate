      * ==================================================================
      * COPYBOOK : CANB0066 - BROKER CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANB0066.
           05  CANB-REC-TYPE        PIC X(2).
           05  CANB-CANCELLATION-NO       PIC X(12).
           05  CANB-BROKER-REF            PIC X(16).
           05  CANB-CURRENCY-CODE         PIC X(3).
           05  CANB-CREATED-BY            PIC X(12).
           05  CANB-LIEN-FLAG             PIC X.
           05  CANB-REMARKS               PIC X(120).
           05  CANB-SURVEYOR-REF          PIC X(12).
           05  CANB-LINE-COUNT            PIC S9(9) COMP.
           05  CANB-PORT-OF-DISCHARGE     PIC X(5).
           05  CANB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANB-FILLER          PIC X(22).
