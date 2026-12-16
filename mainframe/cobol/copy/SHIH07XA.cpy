      * ==================================================================
      * COPYBOOK : SHIH07XA - GULF1HULL SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIH07XA.
           05  SHIH-REC-TYPE        PIC X(2).
           05  SHIH-SHIPMENT-NO           PIC X(12).
           05  SHIH-HULL-REF              PIC X(10).
           05  SHIH-TREATY-REF            PIC X(12).
           05  SHIH-PRIORITY              PIC S9(9) COMP.
           05  SHIH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIH-CREATED-BY            PIC X(12).
           05  SHIH-PERIL-CODE            PIC X(4).
           05  SHIH-LIEN-FLAG             PIC X.
           05  SHIH-REMARKS               PIC X(120).
           05  SHIH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIH-FILLER          PIC X(38).
