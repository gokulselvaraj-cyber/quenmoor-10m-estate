      * ==================================================================
      * COPYBOOK : RECH03KW - GULF HULL RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH03KW.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECOVERY-NO           PIC X(12).
           05  RECH-HULL-REF              PIC X(16).
           05  RECH-PORT-OF-LOADING       PIC X(5).
           05  RECH-STATUS-CODE           PIC X(3).
           05  RECH-UPDATED-TS            PIC X(26).
           05  RECH-LIEN-FLAG             PIC X.
           05  RECH-CANCELLED-FLAG        PIC X.
           05  RECH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECH-VOYAGE-REF            PIC X(16).
           05  RECH-FILLER          PIC X(24).
