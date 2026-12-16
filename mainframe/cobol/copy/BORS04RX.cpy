      * ==================================================================
      * COPYBOOK : BORS04RX - LEVANT STORAGE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORS04RX.
           05  BORS-REC-TYPE        PIC X(2).
           05  BORS-BORDEREAU-NO          PIC X(12).
           05  BORS-STORAGE-REF           PIC X(12).
           05  BORS-TREATY-REF            PIC X(12).
           05  BORS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORS-STATUS-CODE           PIC X(3).
           05  BORS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORS-CANCELLED-FLAG        PIC X.
           05  BORS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORS-APPROVED-FLAG         PIC X.
           05  BORS-CREATED-TS            PIC X(26).
           05  BORS-PRIORITY              PIC S9(9) COMP.
           05  BORS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORS-LINE-COUNT            PIC S9(9) COMP.
           05  BORS-FILLER          PIC X(37).
