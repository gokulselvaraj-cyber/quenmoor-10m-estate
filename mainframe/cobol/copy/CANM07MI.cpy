      * ==================================================================
      * COPYBOOK : CANM07MI - IBERIA1MARINE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANM07MI.
           05  CANM-REC-TYPE        PIC X(2).
           05  CANM-CANCELLATION-NO       PIC X(12).
           05  CANM-MARINE-REF            PIC X(12).
           05  CANM-PORT-OF-LOADING       PIC X(5).
           05  CANM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANM-SURVEYOR-REF          PIC X(12).
           05  CANM-STATUS-CODE           PIC X(3).
           05  CANM-CREATED-TS            PIC X(26).
           05  CANM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANM-VOYAGE-REF            PIC X(16).
           05  CANM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANM-BROKER-REF            PIC X(14).
           05  CANM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANM-FILLER          PIC X(34).
