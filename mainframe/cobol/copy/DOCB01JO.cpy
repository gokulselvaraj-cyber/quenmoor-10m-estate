      * ==================================================================
      * COPYBOOK : DOCB01JO - APAC BROKER DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCB01JO.
           05  DOCB-REC-TYPE        PIC X(2).
           05  DOCB-DOCUMENT-NO           PIC X(12).
           05  DOCB-BROKER-REF            PIC X(16).
           05  DOCB-PERIL-CODE            PIC X(4).
           05  DOCB-APPROVED-FLAG         PIC X.
           05  DOCB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCB-CURRENCY-CODE         PIC X(3).
           05  DOCB-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCB-CANCELLED-FLAG        PIC X.
           05  DOCB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCB-INSURED-NAME          PIC X(60).
           05  DOCB-CREATED-TS            PIC X(26).
           05  DOCB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCB-FILLER          PIC X(28).
