      * ==================================================================
      * COPYBOOK : CLAF007I - FLEET CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF007I.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAUSE-NO             PIC X(12).
           05  CLAF-FLEET-REF             PIC X(12).
           05  CLAF-CURRENCY-CODE         PIC X(3).
           05  CLAF-INSURED-NAME          PIC X(60).
           05  CLAF-QUANTITY              PIC S9(9) COMP.
           05  CLAF-VESSEL-NAME           PIC X(40).
           05  CLAF-CANCELLED-FLAG        PIC X.
           05  CLAF-LINE-COUNT            PIC S9(9) COMP.
           05  CLAF-STATUS-CODE           PIC X(3).
           05  CLAF-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAF-CREATED-TS            PIC X(26).
           05  CLAF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAF-APPROVED-FLAG         PIC X.
           05  CLAF-FILLER          PIC X(22).
