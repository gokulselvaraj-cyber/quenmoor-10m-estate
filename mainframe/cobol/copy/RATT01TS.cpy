      * ==================================================================
      * COPYBOOK : RATT01TS - AMER TRANSIT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATT01TS.
           05  RATT-REC-TYPE        PIC X(2).
           05  RATT-RATE-NO               PIC X(12).
           05  RATT-TRANSIT-REF           PIC X(16).
           05  RATT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATT-LIEN-FLAG             PIC X.
           05  RATT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATT-PORT-OF-DISCHARGE     PIC X(5).
           05  RATT-TREATY-REF            PIC X(12).
           05  RATT-COUNTRY-CODE          PIC X(2).
           05  RATT-PERIL-CODE            PIC X(4).
           05  RATT-INSURED-NAME          PIC X(60).
           05  RATT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATT-CREATED-TS            PIC X(26).
           05  RATT-FILLER          PIC X(32).
