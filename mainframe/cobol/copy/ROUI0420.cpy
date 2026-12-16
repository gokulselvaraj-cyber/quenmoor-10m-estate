      * ==================================================================
      * COPYBOOK : ROUI0420 - BALTIC INLAND ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUI0420.
           05  ROUI-REC-TYPE        PIC X(2).
           05  ROUI-ROUTE-NO              PIC X(12).
           05  ROUI-INLAND-REF            PIC X(16).
           05  ROUI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUI-SURVEYOR-REF          PIC X(12).
           05  ROUI-CREATED-BY            PIC X(12).
           05  ROUI-PRIORITY              PIC S9(9) COMP.
           05  ROUI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUI-PORT-OF-LOADING       PIC X(5).
           05  ROUI-VOYAGE-REF            PIC X(16).
           05  ROUI-CREATED-TS            PIC X(26).
           05  ROUI-APPROVED-FLAG         PIC X.
           05  ROUI-FILLER          PIC X(16).
