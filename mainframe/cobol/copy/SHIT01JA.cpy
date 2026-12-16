      * ==================================================================
      * COPYBOOK : SHIT01JA - APAC TRANSIT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIT01JA.
           05  SHIT-REC-TYPE        PIC X(2).
           05  SHIT-SHIPMENT-NO           PIC X(12).
           05  SHIT-TRANSIT-REF           PIC X(16).
           05  SHIT-PORT-OF-LOADING       PIC X(5).
           05  SHIT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIT-APPROVED-FLAG         PIC X.
           05  SHIT-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIT-CANCELLED-FLAG        PIC X.
           05  SHIT-VOYAGE-REF            PIC X(16).
           05  SHIT-LINE-COUNT            PIC S9(9) COMP.
           05  SHIT-CREATED-BY            PIC X(12).
           05  SHIT-FILLER          PIC X(38).
