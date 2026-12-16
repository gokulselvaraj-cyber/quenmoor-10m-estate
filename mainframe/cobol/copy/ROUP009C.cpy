      * ==================================================================
      * COPYBOOK : ROUP009C - PROJECT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUP009C.
           05  ROUP-REC-TYPE        PIC X(2).
           05  ROUP-ROUTE-NO              PIC X(12).
           05  ROUP-PROJECT-REF           PIC X(16).
           05  ROUP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUP-REMARKS               PIC X(120).
           05  ROUP-PORT-OF-LOADING       PIC X(5).
           05  ROUP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUP-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUP-FILLER          PIC X(16).
