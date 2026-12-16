      * ==================================================================
      * COPYBOOK : LINI03SI - GULF INLAND LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINI03SI.
           05  LINI-REC-TYPE        PIC X(2).
           05  LINI-LINESLIP-NO           PIC X(12).
           05  LINI-INLAND-REF            PIC X(12).
           05  LINI-VOYAGE-REF            PIC X(16).
           05  LINI-VESSEL-NAME           PIC X(40).
           05  LINI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINI-STATUS-CODE           PIC X(3).
           05  LINI-UPDATED-TS            PIC X(26).
           05  LINI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINI-COUNTRY-CODE          PIC X(2).
           05  LINI-PORT-OF-DISCHARGE     PIC X(5).
           05  LINI-CREATED-BY            PIC X(12).
           05  LINI-CANCELLED-FLAG        PIC X.
           05  LINI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINI-FILLER          PIC X(34).
