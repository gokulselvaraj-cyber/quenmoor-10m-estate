      * ==================================================================
      * COPYBOOK : SHII01WM - AMER INLAND SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHII01WM.
           05  SHII-REC-TYPE        PIC X(2).
           05  SHII-SHIPMENT-NO           PIC X(12).
           05  SHII-INLAND-REF            PIC X(12).
           05  SHII-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHII-PERIL-CODE            PIC X(4).
           05  SHII-LINE-COUNT            PIC S9(9) COMP.
           05  SHII-PORT-OF-DISCHARGE     PIC X(5).
           05  SHII-VESSEL-NAME           PIC X(40).
           05  SHII-CREATED-TS            PIC X(26).
           05  SHII-CURRENCY-CODE         PIC X(3).
           05  SHII-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHII-REMARKS               PIC X(120).
           05  SHII-QUANTITY              PIC S9(9) COMP.
           05  SHII-LIEN-FLAG             PIC X.
           05  SHII-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHII-FILLER          PIC X(38).
