      * ==================================================================
      * COPYBOOK : SHIH07DA - IBERIA1HULL SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIH07DA.
           05  SHIH-REC-TYPE        PIC X(2).
           05  SHIH-SHIPMENT-NO           PIC X(12).
           05  SHIH-HULL-REF              PIC X(10).
           05  SHIH-CARGO-CLASS           PIC X(4).
           05  SHIH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIH-APPROVED-FLAG         PIC X.
           05  SHIH-VOYAGE-REF            PIC X(16).
           05  SHIH-PORT-OF-LOADING       PIC X(5).
           05  SHIH-REMARKS               PIC X(120).
           05  SHIH-VESSEL-NAME           PIC X(40).
           05  SHIH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIH-BROKER-REF            PIC X(14).
           05  SHIH-FILLER          PIC X(38).
