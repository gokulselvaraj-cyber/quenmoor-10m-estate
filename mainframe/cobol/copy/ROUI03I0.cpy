      * ==================================================================
      * COPYBOOK : ROUI03I0 - GULF INLAND ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUI03I0.
           05  ROUI-REC-TYPE        PIC X(2).
           05  ROUI-ROUTE-NO              PIC X(12).
           05  ROUI-INLAND-REF            PIC X(12).
           05  ROUI-CREATED-TS            PIC X(26).
           05  ROUI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUI-BROKER-REF            PIC X(14).
           05  ROUI-APPROVED-FLAG         PIC X.
           05  ROUI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUI-UPDATED-TS            PIC X(26).
           05  ROUI-STATUS-CODE           PIC X(3).
           05  ROUI-CREATED-BY            PIC X(12).
           05  ROUI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUI-CURRENCY-CODE         PIC X(3).
           05  ROUI-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUI-FILLER          PIC X(16).
