      * ==================================================================
      * COPYBOOK : RECH058W - EMEA1HULL RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH058W.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECOVERY-NO           PIC X(12).
           05  RECH-HULL-REF              PIC X(16).
           05  RECH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECH-BROKER-REF            PIC X(14).
           05  RECH-VESSEL-NAME           PIC X(40).
           05  RECH-PORT-OF-LOADING       PIC X(5).
           05  RECH-CARGO-CLASS           PIC X(4).
           05  RECH-PORT-OF-DISCHARGE     PIC X(5).
           05  RECH-FILLER          PIC X(24).
