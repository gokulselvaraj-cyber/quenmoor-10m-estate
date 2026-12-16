      * ==================================================================
      * COPYBOOK : ROUT00CO - TRANSIT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUT00CO.
           05  ROUT-REC-TYPE        PIC X(2).
           05  ROUT-ROUTE-NO              PIC X(12).
           05  ROUT-TRANSIT-REF           PIC X(12).
           05  ROUT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUT-BROKER-REF            PIC X(14).
           05  ROUT-PRIORITY              PIC S9(9) COMP.
           05  ROUT-LINE-COUNT            PIC S9(9) COMP.
           05  ROUT-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUT-PORT-OF-LOADING       PIC X(5).
           05  ROUT-FILLER          PIC X(16).
