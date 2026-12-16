      * ==================================================================
      * COPYBOOK : SHIB07QM - IBERIA1BROKER SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIB07QM.
           05  SHIB-REC-TYPE        PIC X(2).
           05  SHIB-SHIPMENT-NO           PIC X(12).
           05  SHIB-BROKER-REF            PIC X(10).
           05  SHIB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIB-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIB-QUANTITY              PIC S9(9) COMP.
           05  SHIB-LIEN-FLAG             PIC X.
           05  SHIB-VESSEL-NAME           PIC X(40).
           05  SHIB-APPROVED-FLAG         PIC X.
           05  SHIB-PRIORITY              PIC S9(9) COMP.
           05  SHIB-PERIL-CODE            PIC X(4).
           05  SHIB-PORT-OF-LOADING       PIC X(5).
           05  SHIB-VOYAGE-REF            PIC X(16).
           05  SHIB-STATUS-CODE           PIC X(3).
           05  SHIB-FILLER          PIC X(38).
