      * ==================================================================
      * COPYBOOK : SHIL01HM - APAC LIABILITY SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIL01HM.
           05  SHIL-REC-TYPE        PIC X(2).
           05  SHIL-SHIPMENT-NO           PIC X(12).
           05  SHIL-LIABILITY-REF         PIC X(10).
           05  SHIL-CONTACT-EMAIL         PIC X(80).
           05  SHIL-STATUS-CODE           PIC X(3).
           05  SHIL-CARGO-CLASS           PIC X(4).
           05  SHIL-BROKER-REF            PIC X(14).
           05  SHIL-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIL-FILLER          PIC X(26).
