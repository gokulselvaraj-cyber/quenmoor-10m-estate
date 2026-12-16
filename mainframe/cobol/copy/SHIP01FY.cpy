      * ==================================================================
      * COPYBOOK : SHIP01FY - APAC PROJECT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIP01FY.
           05  SHIP-REC-TYPE        PIC X(2).
           05  SHIP-SHIPMENT-NO           PIC X(12).
           05  SHIP-PROJECT-REF           PIC X(16).
           05  SHIP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIP-EXPIRY-DATE           PIC 9(8).
           05  SHIP-EXPIRY-DATE-R REDEFINES SHIP-EXPIRY-DATE.
               10  SHIP-YYYY  PIC 9(4).
               10  SHIP-MM    PIC 99.
               10  SHIP-DD    PIC 99.
           05  SHIP-PERIL-CODE            PIC X(4).
           05  SHIP-VOYAGE-REF            PIC X(16).
           05  SHIP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIP-LIEN-FLAG             PIC X.
           05  SHIP-EFFECTIVE-DATE        PIC 9(8).
           05  SHIP-EFFECTIVE-DATE-R REDEFINES SHIP-EFFECTIVE-DATE.
               10  SHIP-YYYY  PIC 9(4).
               10  SHIP-MM    PIC 99.
               10  SHIP-DD    PIC 99.
           05  SHIP-UPDATED-TS            PIC X(26).
           05  SHIP-VESSEL-NAME           PIC X(40).
           05  SHIP-REMARKS               PIC X(120).
           05  SHIP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIP-PRIORITY              PIC S9(9) COMP.
           05  SHIP-FILLER          PIC X(38).
