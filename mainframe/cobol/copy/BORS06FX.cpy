      * ==================================================================
      * COPYBOOK : BORS06FX - AMER1STORAGE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORS06FX.
           05  BORS-REC-TYPE        PIC X(2).
           05  BORS-BORDEREAU-NO          PIC X(12).
           05  BORS-STORAGE-REF           PIC X(12).
           05  BORS-COUNTRY-CODE          PIC X(2).
           05  BORS-UPDATED-TS            PIC X(26).
           05  BORS-CREATED-BY            PIC X(12).
           05  BORS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORS-REMARKS               PIC X(120).
           05  BORS-QUANTITY              PIC S9(9) COMP.
           05  BORS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORS-PORT-OF-DISCHARGE     PIC X(5).
           05  BORS-INSURED-NAME          PIC X(60).
           05  BORS-VESSEL-NAME           PIC X(40).
           05  BORS-PERIL-CODE            PIC X(4).
           05  BORS-FILLER          PIC X(37).
