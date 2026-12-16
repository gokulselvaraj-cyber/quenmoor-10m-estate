      * ==================================================================
      * COPYBOOK : RECM06EK - AMER1MARINE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM06EK.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECOVERY-NO           PIC X(12).
           05  RECM-MARINE-REF            PIC X(10).
           05  RECM-VESSEL-NAME           PIC X(40).
           05  RECM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECM-SURVEYOR-REF          PIC X(12).
           05  RECM-UPDATED-TS            PIC X(26).
           05  RECM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECM-LINE-COUNT            PIC S9(9) COMP.
           05  RECM-PORT-OF-DISCHARGE     PIC X(5).
           05  RECM-CONTACT-EMAIL         PIC X(80).
           05  RECM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECM-FILLER          PIC X(36).
