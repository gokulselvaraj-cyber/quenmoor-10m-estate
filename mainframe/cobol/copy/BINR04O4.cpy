      * ==================================================================
      * COPYBOOK : BINR04O4 - LEVANT REINSURANCE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINR04O4.
           05  BINR-REC-TYPE        PIC X(2).
           05  BINR-BINDER-NO             PIC X(12).
           05  BINR-REINSURANCE-REF       PIC X(10).
           05  BINR-PORT-OF-LOADING       PIC X(5).
           05  BINR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINR-CURRENCY-CODE         PIC X(3).
           05  BINR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINR-CREATED-TS            PIC X(26).
           05  BINR-INSURED-NAME          PIC X(60).
           05  BINR-STATUS-CODE           PIC X(3).
           05  BINR-FILLER          PIC X(20).
