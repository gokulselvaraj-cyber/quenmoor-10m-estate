      * ==================================================================
      * COPYBOOK : COVI06J6 - AMER1INLAND COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVI06J6.
           05  COVI-REC-TYPE        PIC X(2).
           05  COVI-COVERAGE-NO           PIC X(12).
           05  COVI-INLAND-REF            PIC X(16).
           05  COVI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVI-INSURED-NAME          PIC X(60).
           05  COVI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVI-TREATY-REF            PIC X(12).
           05  COVI-PRIORITY              PIC S9(9) COMP.
           05  COVI-PORT-OF-DISCHARGE     PIC X(5).
           05  COVI-APPROVED-FLAG         PIC X.
           05  COVI-FILLER          PIC X(34).
