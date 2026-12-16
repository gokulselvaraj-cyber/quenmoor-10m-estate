      * ==================================================================
      * COPYBOOK : CLAH01GI - APAC HULL CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH01GI.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAUSE-NO             PIC X(12).
           05  CLAH-HULL-REF              PIC X(16).
           05  CLAH-COUNTRY-CODE          PIC X(2).
           05  CLAH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAH-TREATY-REF            PIC X(12).
           05  CLAH-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAH-PRIORITY              PIC S9(9) COMP.
           05  CLAH-FILLER          PIC X(34).
