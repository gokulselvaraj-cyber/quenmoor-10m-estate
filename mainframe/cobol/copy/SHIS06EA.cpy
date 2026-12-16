      * ==================================================================
      * COPYBOOK : SHIS06EA - AMER1STORAGE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIS06EA.
           05  SHIS-REC-TYPE        PIC X(2).
           05  SHIS-SHIPMENT-NO           PIC X(12).
           05  SHIS-STORAGE-REF           PIC X(10).
           05  SHIS-CREATED-TS            PIC X(26).
           05  SHIS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIS-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIS-STATUS-CODE           PIC X(3).
           05  SHIS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIS-COUNTRY-CODE          PIC X(2).
           05  SHIS-CREATED-BY            PIC X(12).
           05  SHIS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIS-BROKER-REF            PIC X(14).
           05  SHIS-LIEN-FLAG             PIC X.
           05  SHIS-LINE-COUNT            PIC S9(9) COMP.
           05  SHIS-VOYAGE-REF            PIC X(16).
           05  SHIS-FILLER          PIC X(26).
