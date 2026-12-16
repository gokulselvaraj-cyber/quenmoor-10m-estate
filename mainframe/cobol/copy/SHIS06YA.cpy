      * ==================================================================
      * COPYBOOK : SHIS06YA - NORDIC1STORAGE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIS06YA.
           05  SHIS-REC-TYPE        PIC X(2).
           05  SHIS-SHIPMENT-NO           PIC X(12).
           05  SHIS-STORAGE-REF           PIC X(12).
           05  SHIS-VOYAGE-REF            PIC X(16).
           05  SHIS-TREATY-REF            PIC X(12).
           05  SHIS-PERIL-CODE            PIC X(4).
           05  SHIS-APPROVED-FLAG         PIC X.
           05  SHIS-CREATED-BY            PIC X(12).
           05  SHIS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIS-COUNTRY-CODE          PIC X(2).
           05  SHIS-QUANTITY              PIC S9(9) COMP.
           05  SHIS-LINE-COUNT            PIC S9(9) COMP.
           05  SHIS-CONTACT-EMAIL         PIC X(80).
           05  SHIS-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIS-FILLER          PIC X(26).
