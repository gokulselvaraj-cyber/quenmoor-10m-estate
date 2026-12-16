      * ==================================================================
      * COPYBOOK : RATT069S - AMER1TRANSIT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATT069S.
           05  RATT-REC-TYPE        PIC X(2).
           05  RATT-RATE-NO               PIC X(12).
           05  RATT-TRANSIT-REF           PIC X(16).
           05  RATT-TREATY-REF            PIC X(12).
           05  RATT-INSURED-NAME          PIC X(60).
           05  RATT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATT-PRIORITY              PIC S9(9) COMP.
           05  RATT-CREATED-BY            PIC X(12).
           05  RATT-PERIL-CODE            PIC X(4).
           05  RATT-CANCELLED-FLAG        PIC X.
           05  RATT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATT-QUANTITY              PIC S9(9) COMP.
           05  RATT-COUNTRY-CODE          PIC X(2).
           05  RATT-FILLER          PIC X(32).
