      * ==================================================================
      * COPYBOOK : CARS00E8 - STORAGE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARS00E8.
           05  CARS-REC-TYPE        PIC X(2).
           05  CARS-CARRIER-NO            PIC X(12).
           05  CARS-STORAGE-REF           PIC X(12).
           05  CARS-CREATED-TS            PIC X(26).
           05  CARS-BROKER-REF            PIC X(14).
           05  CARS-INSURED-NAME          PIC X(60).
           05  CARS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARS-CREATED-BY            PIC X(12).
           05  CARS-TREATY-REF            PIC X(12).
           05  CARS-REMARKS               PIC X(120).
           05  CARS-FILLER          PIC X(24).
