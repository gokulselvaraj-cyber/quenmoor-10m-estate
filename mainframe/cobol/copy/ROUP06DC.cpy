      * ==================================================================
      * COPYBOOK : ROUP06DC - AMER1PROJECT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUP06DC.
           05  ROUP-REC-TYPE        PIC X(2).
           05  ROUP-ROUTE-NO              PIC X(12).
           05  ROUP-PROJECT-REF           PIC X(12).
           05  ROUP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUP-SURVEYOR-REF          PIC X(12).
           05  ROUP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUP-PERIL-CODE            PIC X(4).
           05  ROUP-UPDATED-TS            PIC X(26).
           05  ROUP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUP-PORT-OF-LOADING       PIC X(5).
           05  ROUP-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUP-FILLER          PIC X(16).
