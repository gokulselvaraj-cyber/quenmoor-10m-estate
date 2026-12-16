      * ==================================================================
      * COPYBOOK : RECF07RZ - IBERIA1FLEET RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF07RZ.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECONCILIATION-NO     PIC X(12).
           05  RECF-FLEET-REF             PIC X(12).
           05  RECF-CURRENCY-CODE         PIC X(3).
           05  RECF-CREATED-BY            PIC X(12).
           05  RECF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECF-PERIL-CODE            PIC X(4).
           05  RECF-LIEN-FLAG             PIC X.
           05  RECF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECF-PORT-OF-DISCHARGE     PIC X(5).
           05  RECF-REMARKS               PIC X(120).
           05  RECF-FILLER          PIC X(39).
