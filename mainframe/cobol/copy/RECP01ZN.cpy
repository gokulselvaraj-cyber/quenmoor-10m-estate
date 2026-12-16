      * ==================================================================
      * COPYBOOK : RECP01ZN - AMER PROJECT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP01ZN.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECONCILIATION-NO     PIC X(12).
           05  RECP-PROJECT-REF           PIC X(10).
           05  RECP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECP-APPROVED-FLAG         PIC X.
           05  RECP-QUANTITY              PIC S9(9) COMP.
           05  RECP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECP-CREATED-BY            PIC X(12).
           05  RECP-LIEN-FLAG             PIC X.
           05  RECP-CURRENCY-CODE         PIC X(3).
           05  RECP-VOYAGE-REF            PIC X(16).
           05  RECP-FILLER          PIC X(27).
