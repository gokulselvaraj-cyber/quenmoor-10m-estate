      * ==================================================================
      * COPYBOOK : ROUT05WO - APAC1TRANSIT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUT05WO.
           05  ROUT-REC-TYPE        PIC X(2).
           05  ROUT-ROUTE-NO              PIC X(12).
           05  ROUT-TRANSIT-REF           PIC X(16).
           05  ROUT-PERIL-CODE            PIC X(4).
           05  ROUT-LINE-COUNT            PIC S9(9) COMP.
           05  ROUT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUT-UPDATED-TS            PIC X(26).
           05  ROUT-REMARKS               PIC X(120).
           05  ROUT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUT-PORT-OF-LOADING       PIC X(5).
           05  ROUT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUT-PRIORITY              PIC S9(9) COMP.
           05  ROUT-VESSEL-NAME           PIC X(40).
           05  ROUT-FILLER          PIC X(16).
