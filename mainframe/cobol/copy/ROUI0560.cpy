      * ==================================================================
      * COPYBOOK : ROUI0560 - EMEA1INLAND ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUI0560.
           05  ROUI-REC-TYPE        PIC X(2).
           05  ROUI-ROUTE-NO              PIC X(12).
           05  ROUI-INLAND-REF            PIC X(16).
           05  ROUI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUI-QUANTITY              PIC S9(9) COMP.
           05  ROUI-SURVEYOR-REF          PIC X(12).
           05  ROUI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUI-VOYAGE-REF            PIC X(16).
           05  ROUI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUI-INSURED-NAME          PIC X(60).
           05  ROUI-UPDATED-TS            PIC X(26).
           05  ROUI-TREATY-REF            PIC X(12).
           05  ROUI-LIEN-FLAG             PIC X.
           05  ROUI-FILLER          PIC X(16).
