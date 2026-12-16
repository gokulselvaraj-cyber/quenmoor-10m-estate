      * ==================================================================
      * COPYBOOK : RECH06WW - NORDIC1HULL RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH06WW.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECOVERY-NO           PIC X(12).
           05  RECH-HULL-REF              PIC X(16).
           05  RECH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECH-PERIL-CODE            PIC X(4).
           05  RECH-APPROVED-FLAG         PIC X.
           05  RECH-VESSEL-NAME           PIC X(40).
           05  RECH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECH-CARGO-CLASS           PIC X(4).
           05  RECH-PRIORITY              PIC S9(9) COMP.
           05  RECH-FILLER          PIC X(24).
