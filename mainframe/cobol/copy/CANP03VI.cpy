      * ==================================================================
      * COPYBOOK : CANP03VI - GULF PROJECT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANP03VI.
           05  CANP-REC-TYPE        PIC X(2).
           05  CANP-CANCELLATION-NO       PIC X(12).
           05  CANP-PROJECT-REF           PIC X(10).
           05  CANP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANP-CREATED-BY            PIC X(12).
           05  CANP-LIEN-FLAG             PIC X.
           05  CANP-VOYAGE-REF            PIC X(16).
           05  CANP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANP-STATUS-CODE           PIC X(3).
           05  CANP-CURRENCY-CODE         PIC X(3).
           05  CANP-REMARKS               PIC X(120).
           05  CANP-VESSEL-NAME           PIC X(40).
           05  CANP-FILLER          PIC X(22).
