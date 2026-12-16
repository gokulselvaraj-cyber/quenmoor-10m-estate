      * ==================================================================
      * COPYBOOK : COVH07JU - IBERIA1HULL COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVH07JU.
           05  COVH-REC-TYPE        PIC X(2).
           05  COVH-COVERAGE-NO           PIC X(12).
           05  COVH-HULL-REF              PIC X(10).
           05  COVH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVH-PORT-OF-DISCHARGE     PIC X(5).
           05  COVH-PRIORITY              PIC S9(9) COMP.
           05  COVH-PERIL-CODE            PIC X(4).
           05  COVH-APPROVED-FLAG         PIC X.
           05  COVH-CREATED-TS            PIC X(26).
           05  COVH-BROKER-REF            PIC X(14).
           05  COVH-CURRENCY-CODE         PIC X(3).
           05  COVH-LINE-COUNT            PIC S9(9) COMP.
           05  COVH-VOYAGE-REF            PIC X(16).
           05  COVH-FILLER          PIC X(34).
