      * ==================================================================
      * COPYBOOK : ROUT048O - BALTIC TRANSIT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUT048O.
           05  ROUT-REC-TYPE        PIC X(2).
           05  ROUT-ROUTE-NO              PIC X(12).
           05  ROUT-TRANSIT-REF           PIC X(10).
           05  ROUT-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUT-EXPIRY-DATE           PIC 9(8).
           05  ROUT-EXPIRY-DATE-R REDEFINES ROUT-EXPIRY-DATE.
               10  ROUT-YYYY  PIC 9(4).
               10  ROUT-MM    PIC 99.
               10  ROUT-DD    PIC 99.
           05  ROUT-CREATED-BY            PIC X(12).
           05  ROUT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUT-VESSEL-NAME           PIC X(40).
           05  ROUT-PORT-OF-LOADING       PIC X(5).
           05  ROUT-PRIORITY              PIC S9(9) COMP.
           05  ROUT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUT-FILLER          PIC X(16).
