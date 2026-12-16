      * ==================================================================
      * COPYBOOK : RECB02U8 - IBERIA BROKER RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB02U8.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECOVERY-NO           PIC X(12).
           05  RECB-BROKER-REF            PIC X(16).
           05  RECB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECB-PORT-OF-DISCHARGE     PIC X(5).
           05  RECB-VOYAGE-REF            PIC X(16).
           05  RECB-APPROVED-FLAG         PIC X.
           05  RECB-UPDATED-TS            PIC X(26).
           05  RECB-STATUS-CODE           PIC X(3).
           05  RECB-CONTACT-EMAIL         PIC X(80).
           05  RECB-FILLER          PIC X(24).
