      * ==================================================================
      * COPYBOOK : SHIF00KA - EMEA FLEET SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIF00KA.
           05  SHIF-REC-TYPE        PIC X(2).
           05  SHIF-SHIPMENT-NO           PIC X(12).
           05  SHIF-FLEET-REF             PIC X(16).
           05  SHIF-CANCELLED-FLAG        PIC X.
           05  SHIF-REMARKS               PIC X(120).
           05  SHIF-CONTACT-EMAIL         PIC X(80).
           05  SHIF-PERIL-CODE            PIC X(4).
           05  SHIF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIF-COUNTRY-CODE          PIC X(2).
           05  SHIF-TREATY-REF            PIC X(12).
           05  SHIF-FILLER          PIC X(26).
