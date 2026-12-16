      * ==================================================================
      * COPYBOOK : RECH02GW - NORDIC HULL RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH02GW.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECOVERY-NO           PIC X(12).
           05  RECH-HULL-REF              PIC X(10).
           05  RECH-PORT-OF-LOADING       PIC X(5).
           05  RECH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECH-BROKER-REF            PIC X(14).
           05  RECH-CANCELLED-FLAG        PIC X.
           05  RECH-PORT-OF-DISCHARGE     PIC X(5).
           05  RECH-PRIORITY              PIC S9(9) COMP.
           05  RECH-UPDATED-TS            PIC X(26).
           05  RECH-FILLER          PIC X(24).
