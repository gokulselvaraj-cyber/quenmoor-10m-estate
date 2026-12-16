      * ==================================================================
      * COPYBOOK : SHIL07LM - IBERIA1LIABILITY SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIL07LM.
           05  SHIL-REC-TYPE        PIC X(2).
           05  SHIL-SHIPMENT-NO           PIC X(12).
           05  SHIL-LIABILITY-REF         PIC X(16).
           05  SHIL-LINE-COUNT            PIC S9(9) COMP.
           05  SHIL-LIEN-FLAG             PIC X.
           05  SHIL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIL-BROKER-REF            PIC X(14).
           05  SHIL-INSURED-NAME          PIC X(60).
           05  SHIL-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIL-PRIORITY              PIC S9(9) COMP.
           05  SHIL-FILLER          PIC X(26).
