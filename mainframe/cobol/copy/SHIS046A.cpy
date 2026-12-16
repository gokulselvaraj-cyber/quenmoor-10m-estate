      * ==================================================================
      * COPYBOOK : SHIS046A - BALTIC STORAGE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIS046A.
           05  SHIS-REC-TYPE        PIC X(2).
           05  SHIS-SHIPMENT-NO           PIC X(12).
           05  SHIS-STORAGE-REF           PIC X(10).
           05  SHIS-CANCELLED-FLAG        PIC X.
           05  SHIS-REMARKS               PIC X(120).
           05  SHIS-PORT-OF-LOADING       PIC X(5).
           05  SHIS-CREATED-TS            PIC X(26).
           05  SHIS-INSURED-NAME          PIC X(60).
           05  SHIS-CREATED-BY            PIC X(12).
           05  SHIS-CONTACT-EMAIL         PIC X(80).
           05  SHIS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIS-BROKER-REF            PIC X(14).
           05  SHIS-FILLER          PIC X(26).
