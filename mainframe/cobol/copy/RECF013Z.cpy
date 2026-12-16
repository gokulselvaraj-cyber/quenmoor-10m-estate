      * ==================================================================
      * COPYBOOK : RECF013Z - EMEA FLEET RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF013Z.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECONCILIATION-NO     PIC X(12).
           05  RECF-FLEET-REF             PIC X(16).
           05  RECF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECF-CANCELLED-FLAG        PIC X.
           05  RECF-INSURED-NAME          PIC X(60).
           05  RECF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECF-PORT-OF-DISCHARGE     PIC X(5).
           05  RECF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECF-CREATED-TS            PIC X(26).
           05  RECF-TREATY-REF            PIC X(12).
           05  RECF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECF-FILLER          PIC X(39).
