      * ==================================================================
      * COPYBOOK : RECH04OW - LEVANT HULL RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH04OW.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECOVERY-NO           PIC X(12).
           05  RECH-HULL-REF              PIC X(12).
           05  RECH-REMARKS               PIC X(120).
           05  RECH-PORT-OF-DISCHARGE     PIC X(5).
           05  RECH-VOYAGE-REF            PIC X(16).
           05  RECH-PRIORITY              PIC S9(9) COMP.
           05  RECH-LINE-COUNT            PIC S9(9) COMP.
           05  RECH-CARGO-CLASS           PIC X(4).
           05  RECH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECH-UPDATED-TS            PIC X(26).
           05  RECH-CURRENCY-CODE         PIC X(3).
           05  RECH-FILLER          PIC X(24).
