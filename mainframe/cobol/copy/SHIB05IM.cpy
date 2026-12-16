      * ==================================================================
      * COPYBOOK : SHIB05IM - EMEA1BROKER SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIB05IM.
           05  SHIB-REC-TYPE        PIC X(2).
           05  SHIB-SHIPMENT-NO           PIC X(12).
           05  SHIB-BROKER-REF            PIC X(10).
           05  SHIB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIB-APPROVED-FLAG         PIC X.
           05  SHIB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIB-VOYAGE-REF            PIC X(16).
           05  SHIB-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIB-CONTACT-EMAIL         PIC X(80).
           05  SHIB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIB-REMARKS               PIC X(120).
           05  SHIB-CREATED-TS            PIC X(26).
           05  SHIB-FILLER          PIC X(38).
