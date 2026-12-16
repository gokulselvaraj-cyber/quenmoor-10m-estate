      * ==================================================================
      * COPYBOOK : CONH07XY - GULF1HULL CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH07XY.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONTAINER-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(10).
           05  CONH-PERIL-CODE            PIC X(4).
           05  CONH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONH-QUANTITY              PIC S9(9) COMP.
           05  CONH-VESSEL-NAME           PIC X(40).
           05  CONH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONH-PORT-OF-DISCHARGE     PIC X(5).
           05  CONH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONH-CANCELLED-FLAG        PIC X.
           05  CONH-COUNTRY-CODE          PIC X(2).
           05  CONH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONH-CONTACT-EMAIL         PIC X(80).
           05  CONH-FILLER          PIC X(38).
