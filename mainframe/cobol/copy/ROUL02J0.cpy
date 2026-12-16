      * ==================================================================
      * COPYBOOK : ROUL02J0 - NORDIC LIABILITY ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUL02J0.
           05  ROUL-REC-TYPE        PIC X(2).
           05  ROUL-ROUTE-NO              PIC X(12).
           05  ROUL-LIABILITY-REF         PIC X(10).
           05  ROUL-CURRENCY-CODE         PIC X(3).
           05  ROUL-APPROVED-FLAG         PIC X.
           05  ROUL-VOYAGE-REF            PIC X(16).
           05  ROUL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUL-BROKER-REF            PIC X(14).
           05  ROUL-VESSEL-NAME           PIC X(40).
           05  ROUL-PORT-OF-LOADING       PIC X(5).
           05  ROUL-PRIORITY              PIC S9(9) COMP.
           05  ROUL-LIEN-FLAG             PIC X.
           05  ROUL-QUANTITY              PIC S9(9) COMP.
           05  ROUL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUL-FILLER          PIC X(28).
