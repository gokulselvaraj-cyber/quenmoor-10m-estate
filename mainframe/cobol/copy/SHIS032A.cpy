      * ==================================================================
      * COPYBOOK : SHIS032A - IBERIA STORAGE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIS032A.
           05  SHIS-REC-TYPE        PIC X(2).
           05  SHIS-SHIPMENT-NO           PIC X(12).
           05  SHIS-STORAGE-REF           PIC X(12).
           05  SHIS-VESSEL-NAME           PIC X(40).
           05  SHIS-REMARKS               PIC X(120).
           05  SHIS-APPROVED-FLAG         PIC X.
           05  SHIS-CREATED-TS            PIC X(26).
           05  SHIS-PORT-OF-LOADING       PIC X(5).
           05  SHIS-TREATY-REF            PIC X(12).
           05  SHIS-VOYAGE-REF            PIC X(16).
           05  SHIS-UPDATED-TS            PIC X(26).
           05  SHIS-PERIL-CODE            PIC X(4).
           05  SHIS-CURRENCY-CODE         PIC X(3).
           05  SHIS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIS-FILLER          PIC X(26).
