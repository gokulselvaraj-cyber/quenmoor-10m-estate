      * ==================================================================
      * COPYBOOK : CANT05MU - APAC1TRANSIT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANT05MU.
           05  CANT-REC-TYPE        PIC X(2).
           05  CANT-CANCELLATION-NO       PIC X(12).
           05  CANT-TRANSIT-REF           PIC X(10).
           05  CANT-TREATY-REF            PIC X(12).
           05  CANT-UPDATED-TS            PIC X(26).
           05  CANT-VESSEL-NAME           PIC X(40).
           05  CANT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANT-CANCELLED-FLAG        PIC X.
           05  CANT-INSURED-NAME          PIC X(60).
           05  CANT-PORT-OF-DISCHARGE     PIC X(5).
           05  CANT-CONTACT-EMAIL         PIC X(80).
           05  CANT-APPROVED-FLAG         PIC X.
           05  CANT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANT-FILLER          PIC X(22).
