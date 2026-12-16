      * ==================================================================
      * COPYBOOK : INCS02Y1 - IBERIA STORAGE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCS02Y1.
           05  INCS-REC-TYPE        PIC X(2).
           05  INCS-INCIDENT-NO           PIC X(12).
           05  INCS-STORAGE-REF           PIC X(10).
           05  INCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCS-BROKER-REF            PIC X(14).
           05  INCS-PORT-OF-DISCHARGE     PIC X(5).
           05  INCS-QUANTITY              PIC S9(9) COMP.
           05  INCS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCS-APPROVED-FLAG         PIC X.
           05  INCS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCS-VOYAGE-REF            PIC X(16).
           05  INCS-LIEN-FLAG             PIC X.
           05  INCS-FILLER          PIC X(17).
