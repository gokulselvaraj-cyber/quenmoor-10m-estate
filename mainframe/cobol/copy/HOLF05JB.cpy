      * ==================================================================
      * COPYBOOK : HOLF05JB - EMEA1FLEET HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLF05JB.
           05  HOLF-REC-TYPE        PIC X(2).
           05  HOLF-HOLD-NO               PIC X(12).
           05  HOLF-FLEET-REF             PIC X(16).
           05  HOLF-VOYAGE-REF            PIC X(16).
           05  HOLF-CANCELLED-FLAG        PIC X.
           05  HOLF-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLF-VESSEL-NAME           PIC X(40).
           05  HOLF-PORT-OF-LOADING       PIC X(5).
           05  HOLF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLF-UPDATED-TS            PIC X(26).
           05  HOLF-STATUS-CODE           PIC X(3).
           05  HOLF-FILLER          PIC X(39).
