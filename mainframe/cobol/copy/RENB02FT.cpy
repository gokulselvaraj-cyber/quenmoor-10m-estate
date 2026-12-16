      * ==================================================================
      * COPYBOOK : RENB02FT - NORDIC BROKER RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENB02FT.
           05  RENB-REC-TYPE        PIC X(2).
           05  RENB-RENEWAL-NO            PIC X(12).
           05  RENB-BROKER-REF            PIC X(16).
           05  RENB-CURRENCY-CODE         PIC X(3).
           05  RENB-PORT-OF-DISCHARGE     PIC X(5).
           05  RENB-UPDATED-TS            PIC X(26).
           05  RENB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENB-APPROVED-FLAG         PIC X.
           05  RENB-LIEN-FLAG             PIC X.
           05  RENB-INSURED-NAME          PIC X(60).
           05  RENB-CREATED-BY            PIC X(12).
           05  RENB-FILLER          PIC X(33).
