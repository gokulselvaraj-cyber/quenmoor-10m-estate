      * ==================================================================
      * COPYBOOK : SALO067X - AMER1OFFSHORE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALO067X.
           05  SALO-REC-TYPE        PIC X(2).
           05  SALO-SALVAGE-NO            PIC X(12).
           05  SALO-OFFSHORE-REF          PIC X(16).
           05  SALO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALO-CREATED-TS            PIC X(26).
           05  SALO-PRIORITY              PIC S9(9) COMP.
           05  SALO-COUNTRY-CODE          PIC X(2).
           05  SALO-CANCELLED-FLAG        PIC X.
           05  SALO-PORT-OF-LOADING       PIC X(5).
           05  SALO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALO-INSURED-NAME          PIC X(60).
           05  SALO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALO-BROKER-REF            PIC X(14).
           05  SALO-REMARKS               PIC X(120).
           05  SALO-FILLER          PIC X(37).
