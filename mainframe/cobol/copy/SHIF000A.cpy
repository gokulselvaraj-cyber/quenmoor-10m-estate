      * ==================================================================
      * COPYBOOK : SHIF000A - FLEET SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIF000A.
           05  SHIF-REC-TYPE        PIC X(2).
           05  SHIF-SHIPMENT-NO           PIC X(12).
           05  SHIF-FLEET-REF             PIC X(12).
           05  SHIF-SURVEYOR-REF          PIC X(12).
           05  SHIF-LIEN-FLAG             PIC X.
           05  SHIF-STATUS-CODE           PIC X(3).
           05  SHIF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIF-PORT-OF-LOADING       PIC X(5).
           05  SHIF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIF-UPDATED-TS            PIC X(26).
           05  SHIF-CONTACT-EMAIL         PIC X(80).
           05  SHIF-LINE-COUNT            PIC S9(9) COMP.
           05  SHIF-FILLER          PIC X(26).
