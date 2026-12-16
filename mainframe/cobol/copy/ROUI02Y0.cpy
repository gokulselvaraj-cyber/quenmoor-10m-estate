      * ==================================================================
      * COPYBOOK : ROUI02Y0 - IBERIA INLAND ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUI02Y0.
           05  ROUI-REC-TYPE        PIC X(2).
           05  ROUI-ROUTE-NO              PIC X(12).
           05  ROUI-INLAND-REF            PIC X(16).
           05  ROUI-LIEN-FLAG             PIC X.
           05  ROUI-PRIORITY              PIC S9(9) COMP.
           05  ROUI-BROKER-REF            PIC X(14).
           05  ROUI-COUNTRY-CODE          PIC X(2).
           05  ROUI-INSURED-NAME          PIC X(60).
           05  ROUI-CANCELLED-FLAG        PIC X.
           05  ROUI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUI-FILLER          PIC X(16).
