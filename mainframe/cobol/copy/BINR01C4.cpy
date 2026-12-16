      * ==================================================================
      * COPYBOOK : BINR01C4 - APAC REINSURANCE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINR01C4.
           05  BINR-REC-TYPE        PIC X(2).
           05  BINR-BINDER-NO             PIC X(12).
           05  BINR-REINSURANCE-REF       PIC X(16).
           05  BINR-CREATED-TS            PIC X(26).
           05  BINR-COUNTRY-CODE          PIC X(2).
           05  BINR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINR-PORT-OF-DISCHARGE     PIC X(5).
           05  BINR-PRIORITY              PIC S9(9) COMP.
           05  BINR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINR-LINE-COUNT            PIC S9(9) COMP.
           05  BINR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINR-FILLER          PIC X(20).
