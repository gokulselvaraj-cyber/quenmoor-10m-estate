      * ==================================================================
      * COPYBOOK : SHIS07IA - IBERIA1STORAGE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIS07IA.
           05  SHIS-REC-TYPE        PIC X(2).
           05  SHIS-SHIPMENT-NO           PIC X(12).
           05  SHIS-STORAGE-REF           PIC X(12).
           05  SHIS-LINE-COUNT            PIC S9(9) COMP.
           05  SHIS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIS-UPDATED-TS            PIC X(26).
           05  SHIS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIS-INSURED-NAME          PIC X(60).
           05  SHIS-PORT-OF-LOADING       PIC X(5).
           05  SHIS-FILLER          PIC X(26).
