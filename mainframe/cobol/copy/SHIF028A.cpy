      * ==================================================================
      * COPYBOOK : SHIF028A - NORDIC FLEET SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIF028A.
           05  SHIF-REC-TYPE        PIC X(2).
           05  SHIF-SHIPMENT-NO           PIC X(12).
           05  SHIF-FLEET-REF             PIC X(10).
           05  SHIF-CURRENCY-CODE         PIC X(3).
           05  SHIF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIF-APPROVED-FLAG         PIC X.
           05  SHIF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIF-LINE-COUNT            PIC S9(9) COMP.
           05  SHIF-STATUS-CODE           PIC X(3).
           05  SHIF-TREATY-REF            PIC X(12).
           05  SHIF-CREATED-TS            PIC X(26).
           05  SHIF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIF-LIEN-FLAG             PIC X.
           05  SHIF-FILLER          PIC X(26).
