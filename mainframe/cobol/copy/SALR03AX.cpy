      * ==================================================================
      * COPYBOOK : SALR03AX - IBERIA REINSURANCE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALR03AX.
           05  SALR-REC-TYPE        PIC X(2).
           05  SALR-SALVAGE-NO            PIC X(12).
           05  SALR-REINSURANCE-REF       PIC X(10).
           05  SALR-PRIORITY              PIC S9(9) COMP.
           05  SALR-VESSEL-NAME           PIC X(40).
           05  SALR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALR-VOYAGE-REF            PIC X(16).
           05  SALR-PORT-OF-DISCHARGE     PIC X(5).
           05  SALR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALR-QUANTITY              PIC S9(9) COMP.
           05  SALR-APPROVED-FLAG         PIC X.
           05  SALR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALR-SURVEYOR-REF          PIC X(12).
           05  SALR-CANCELLED-FLAG        PIC X.
           05  SALR-FILLER          PIC X(25).
