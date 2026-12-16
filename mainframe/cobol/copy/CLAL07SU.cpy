      * ==================================================================
      * COPYBOOK : CLAL07SU - GULF1LIABILITY CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL07SU.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAUSE-NO             PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(12).
           05  CLAL-BROKER-REF            PIC X(14).
           05  CLAL-PRIORITY              PIC S9(9) COMP.
           05  CLAL-INSURED-NAME          PIC X(60).
           05  CLAL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAL-LINE-COUNT            PIC S9(9) COMP.
           05  CLAL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAL-APPROVED-FLAG         PIC X.
           05  CLAL-CREATED-TS            PIC X(26).
           05  CLAL-CURRENCY-CODE         PIC X(3).
           05  CLAL-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAL-LIEN-FLAG             PIC X.
           05  CLAL-FILLER          PIC X(22).
