      * ==================================================================
      * COPYBOOK : ROUT084O - GULF1TRANSIT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUT084O.
           05  ROUT-REC-TYPE        PIC X(2).
           05  ROUT-ROUTE-NO              PIC X(12).
           05  ROUT-TRANSIT-REF           PIC X(12).
           05  ROUT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUT-CURRENCY-CODE         PIC X(3).
           05  ROUT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUT-UPDATED-TS            PIC X(26).
           05  ROUT-BROKER-REF            PIC X(14).
           05  ROUT-COUNTRY-CODE          PIC X(2).
           05  ROUT-APPROVED-FLAG         PIC X.
           05  ROUT-PRIORITY              PIC S9(9) COMP.
           05  ROUT-LINE-COUNT            PIC S9(9) COMP.
           05  ROUT-CREATED-TS            PIC X(26).
           05  ROUT-FILLER          PIC X(16).
