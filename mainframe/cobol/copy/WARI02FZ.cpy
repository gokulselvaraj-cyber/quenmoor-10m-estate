      * ==================================================================
      * COPYBOOK : WARI02FZ - NORDIC INLAND WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARI02FZ.
           05  WARI-REC-TYPE        PIC X(2).
           05  WARI-WARRANTY-NO           PIC X(12).
           05  WARI-INLAND-REF            PIC X(16).
           05  WARI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARI-APPROVED-FLAG         PIC X.
           05  WARI-QUANTITY              PIC S9(9) COMP.
           05  WARI-STATUS-CODE           PIC X(3).
           05  WARI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARI-UPDATED-TS            PIC X(26).
           05  WARI-PORT-OF-DISCHARGE     PIC X(5).
           05  WARI-TREATY-REF            PIC X(12).
           05  WARI-FILLER          PIC X(39).
