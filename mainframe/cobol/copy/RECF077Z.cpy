      * ==================================================================
      * COPYBOOK : RECF077Z - NORDIC1FLEET RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF077Z.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECONCILIATION-NO     PIC X(12).
           05  RECF-FLEET-REF             PIC X(16).
           05  RECF-TREATY-REF            PIC X(12).
           05  RECF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECF-STATUS-CODE           PIC X(3).
           05  RECF-CURRENCY-CODE         PIC X(3).
           05  RECF-APPROVED-FLAG         PIC X.
           05  RECF-PRIORITY              PIC S9(9) COMP.
           05  RECF-CREATED-BY            PIC X(12).
           05  RECF-LINE-COUNT            PIC S9(9) COMP.
           05  RECF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECF-PORT-OF-DISCHARGE     PIC X(5).
           05  RECF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECF-UPDATED-TS            PIC X(26).
           05  RECF-FILLER          PIC X(39).
