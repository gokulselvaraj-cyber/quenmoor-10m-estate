      * ==================================================================
      * COPYBOOK : HOLT05YB - APAC1TRANSIT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLT05YB.
           05  HOLT-REC-TYPE        PIC X(2).
           05  HOLT-HOLD-NO               PIC X(12).
           05  HOLT-TRANSIT-REF           PIC X(16).
           05  HOLT-CANCELLED-FLAG        PIC X.
           05  HOLT-TREATY-REF            PIC X(12).
           05  HOLT-REMARKS               PIC X(120).
           05  HOLT-LIEN-FLAG             PIC X.
           05  HOLT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLT-CREATED-TS            PIC X(26).
           05  HOLT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLT-LINE-COUNT            PIC S9(9) COMP.
           05  HOLT-FILLER          PIC X(27).
