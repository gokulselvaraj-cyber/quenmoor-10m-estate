      * ==================================================================
      * COPYBOOK : PORI07A2 - IBERIA1INLAND PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORI07A2.
           05  PORI-REC-TYPE        PIC X(2).
           05  PORI-PORT-NO               PIC X(12).
           05  PORI-INLAND-REF            PIC X(16).
           05  PORI-APPROVED-FLAG         PIC X.
           05  PORI-VOYAGE-REF            PIC X(16).
           05  PORI-PRIORITY              PIC S9(9) COMP.
           05  PORI-REMARKS               PIC X(120).
           05  PORI-QUANTITY              PIC S9(9) COMP.
           05  PORI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORI-CREATED-BY            PIC X(12).
           05  PORI-PORT-OF-DISCHARGE     PIC X(5).
           05  PORI-UPDATED-TS            PIC X(26).
           05  PORI-FILLER          PIC X(18).
