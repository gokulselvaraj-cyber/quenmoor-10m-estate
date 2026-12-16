      * ==================================================================
      * COPYBOOK : COMB055I - EMEA1BROKER COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMB055I.
           05  COMB-REC-TYPE        PIC X(2).
           05  COMB-COMMISSION-NO         PIC X(12).
           05  COMB-BROKER-REF            PIC X(10).
           05  COMB-QUANTITY              PIC S9(9) COMP.
           05  COMB-PORT-OF-DISCHARGE     PIC X(5).
           05  COMB-VESSEL-NAME           PIC X(40).
           05  COMB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMB-STATUS-CODE           PIC X(3).
           05  COMB-APPROVED-FLAG         PIC X.
           05  COMB-PORT-OF-LOADING       PIC X(5).
           05  COMB-TREATY-REF            PIC X(12).
           05  COMB-FILLER          PIC X(22).
