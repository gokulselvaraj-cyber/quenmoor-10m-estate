      * ==================================================================
      * COPYBOOK : SHIL02LM - NORDIC LIABILITY SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIL02LM.
           05  SHIL-REC-TYPE        PIC X(2).
           05  SHIL-SHIPMENT-NO           PIC X(12).
           05  SHIL-LIABILITY-REF         PIC X(16).
           05  SHIL-CONTACT-EMAIL         PIC X(80).
           05  SHIL-VESSEL-NAME           PIC X(40).
           05  SHIL-CANCELLED-FLAG        PIC X.
           05  SHIL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIL-PERIL-CODE            PIC X(4).
           05  SHIL-STATUS-CODE           PIC X(3).
           05  SHIL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIL-VOYAGE-REF            PIC X(16).
           05  SHIL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIL-FILLER          PIC X(26).
