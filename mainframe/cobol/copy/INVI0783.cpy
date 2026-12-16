      * ==================================================================
      * COPYBOOK : INVI0783 - IBERIA1INLAND INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVI0783.
           05  INVI-REC-TYPE        PIC X(2).
           05  INVI-INVOICE-NO            PIC X(12).
           05  INVI-INLAND-REF            PIC X(16).
           05  INVI-INSURED-NAME          PIC X(60).
           05  INVI-CURRENCY-CODE         PIC X(3).
           05  INVI-PORT-OF-LOADING       PIC X(5).
           05  INVI-APPROVED-FLAG         PIC X.
           05  INVI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVI-TREATY-REF            PIC X(12).
           05  INVI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVI-FILLER          PIC X(19).
