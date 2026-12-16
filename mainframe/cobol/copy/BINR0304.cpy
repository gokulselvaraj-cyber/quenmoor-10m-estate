      * ==================================================================
      * COPYBOOK : BINR0304 - IBERIA REINSURANCE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINR0304.
           05  BINR-REC-TYPE        PIC X(2).
           05  BINR-BINDER-NO             PIC X(12).
           05  BINR-REINSURANCE-REF       PIC X(16).
           05  BINR-CURRENCY-CODE         PIC X(3).
           05  BINR-APPROVED-FLAG         PIC X.
           05  BINR-BROKER-REF            PIC X(14).
           05  BINR-PRIORITY              PIC S9(9) COMP.
           05  BINR-PORT-OF-LOADING       PIC X(5).
           05  BINR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINR-PERIL-CODE            PIC X(4).
           05  BINR-FILLER          PIC X(20).
