      * ==================================================================
      * COPYBOOK : ROUP081C - GULF1PROJECT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUP081C.
           05  ROUP-REC-TYPE        PIC X(2).
           05  ROUP-ROUTE-NO              PIC X(12).
           05  ROUP-PROJECT-REF           PIC X(10).
           05  ROUP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUP-PORT-OF-LOADING       PIC X(5).
           05  ROUP-CANCELLED-FLAG        PIC X.
           05  ROUP-BROKER-REF            PIC X(14).
           05  ROUP-PERIL-CODE            PIC X(4).
           05  ROUP-CREATED-TS            PIC X(26).
           05  ROUP-VESSEL-NAME           PIC X(40).
           05  ROUP-LIEN-FLAG             PIC X.
           05  ROUP-FILLER          PIC X(16).
