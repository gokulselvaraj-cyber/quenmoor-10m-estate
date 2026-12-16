      * ==================================================================
      * COPYBOOK : EXPB0159 - APAC BROKER EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPB0159.
           05  EXPB-REC-TYPE        PIC X(2).
           05  EXPB-EXPOSURE-NO           PIC X(12).
           05  EXPB-BROKER-REF            PIC X(10).
           05  EXPB-PRIORITY              PIC S9(9) COMP.
           05  EXPB-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPB-SURVEYOR-REF          PIC X(12).
           05  EXPB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPB-APPROVED-FLAG         PIC X.
           05  EXPB-TREATY-REF            PIC X(12).
           05  EXPB-FILLER          PIC X(37).
