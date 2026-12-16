      * ==================================================================
      * COPYBOOK : DOCT03OC - GULF TRANSIT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCT03OC.
           05  DOCT-REC-TYPE        PIC X(2).
           05  DOCT-DOCUMENT-NO           PIC X(12).
           05  DOCT-TRANSIT-REF           PIC X(16).
           05  DOCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCT-STATUS-CODE           PIC X(3).
           05  DOCT-PRIORITY              PIC S9(9) COMP.
           05  DOCT-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCT-APPROVED-FLAG         PIC X.
           05  DOCT-INSURED-NAME          PIC X(60).
           05  DOCT-FILLER          PIC X(28).
