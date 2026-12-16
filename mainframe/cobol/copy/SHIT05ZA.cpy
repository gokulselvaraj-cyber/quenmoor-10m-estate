      * ==================================================================
      * COPYBOOK : SHIT05ZA - APAC1TRANSIT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIT05ZA.
           05  SHIT-REC-TYPE        PIC X(2).
           05  SHIT-SHIPMENT-NO           PIC X(12).
           05  SHIT-TRANSIT-REF           PIC X(16).
           05  SHIT-LIEN-FLAG             PIC X.
           05  SHIT-STATUS-CODE           PIC X(3).
           05  SHIT-CONTACT-EMAIL         PIC X(80).
           05  SHIT-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIT-CREATED-TS            PIC X(26).
           05  SHIT-REMARKS               PIC X(120).
           05  SHIT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIT-PERIL-CODE            PIC X(4).
           05  SHIT-CREATED-BY            PIC X(12).
           05  SHIT-FILLER          PIC X(38).
