      * ==================================================================
      * COPYBOOK : DOCT07KC - IBERIA1TRANSIT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCT07KC.
           05  DOCT-REC-TYPE        PIC X(2).
           05  DOCT-DOCUMENT-NO           PIC X(12).
           05  DOCT-TRANSIT-REF           PIC X(16).
           05  DOCT-CONTACT-EMAIL         PIC X(80).
           05  DOCT-QUANTITY              PIC S9(9) COMP.
           05  DOCT-CREATED-TS            PIC X(26).
           05  DOCT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCT-CANCELLED-FLAG        PIC X.
           05  DOCT-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCT-VOYAGE-REF            PIC X(16).
           05  DOCT-FILLER          PIC X(28).
