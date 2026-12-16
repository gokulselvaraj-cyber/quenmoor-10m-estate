      * ==================================================================
      * COPYBOOK : ROUI01U0 - AMER INLAND ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUI01U0.
           05  ROUI-REC-TYPE        PIC X(2).
           05  ROUI-ROUTE-NO              PIC X(12).
           05  ROUI-INLAND-REF            PIC X(10).
           05  ROUI-PERIL-CODE            PIC X(4).
           05  ROUI-BROKER-REF            PIC X(14).
           05  ROUI-VESSEL-NAME           PIC X(40).
           05  ROUI-SURVEYOR-REF          PIC X(12).
           05  ROUI-STATUS-CODE           PIC X(3).
           05  ROUI-CARGO-CLASS           PIC X(4).
           05  ROUI-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUI-LINE-COUNT            PIC S9(9) COMP.
           05  ROUI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUI-FILLER          PIC X(16).
