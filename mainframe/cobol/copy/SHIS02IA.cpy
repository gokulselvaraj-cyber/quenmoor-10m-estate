      * ==================================================================
      * COPYBOOK : SHIS02IA - NORDIC STORAGE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIS02IA.
           05  SHIS-REC-TYPE        PIC X(2).
           05  SHIS-SHIPMENT-NO           PIC X(12).
           05  SHIS-STORAGE-REF           PIC X(12).
           05  SHIS-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIS-CARGO-CLASS           PIC X(4).
           05  SHIS-CANCELLED-FLAG        PIC X.
           05  SHIS-VESSEL-NAME           PIC X(40).
           05  SHIS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIS-LINE-COUNT            PIC S9(9) COMP.
           05  SHIS-SURVEYOR-REF          PIC X(12).
           05  SHIS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIS-FILLER          PIC X(26).
