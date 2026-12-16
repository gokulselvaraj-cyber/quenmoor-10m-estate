      * ==================================================================
      * COPYBOOK : CANB06A6 - AMER1BROKER CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANB06A6.
           05  CANB-REC-TYPE        PIC X(2).
           05  CANB-CANCELLATION-NO       PIC X(12).
           05  CANB-BROKER-REF            PIC X(10).
           05  CANB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANB-SURVEYOR-REF          PIC X(12).
           05  CANB-VESSEL-NAME           PIC X(40).
           05  CANB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANB-REMARKS               PIC X(120).
           05  CANB-APPROVED-FLAG         PIC X.
           05  CANB-INSURED-NAME          PIC X(60).
           05  CANB-FILLER          PIC X(22).
