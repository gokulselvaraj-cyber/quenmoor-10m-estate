      * ==================================================================
      * COPYBOOK : CARS01I8 - APAC STORAGE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARS01I8.
           05  CARS-REC-TYPE        PIC X(2).
           05  CARS-CARRIER-NO            PIC X(12).
           05  CARS-STORAGE-REF           PIC X(10).
           05  CARS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARS-REMARKS               PIC X(120).
           05  CARS-COUNTRY-CODE          PIC X(2).
           05  CARS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARS-TREATY-REF            PIC X(12).
           05  CARS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARS-CANCELLED-FLAG        PIC X.
           05  CARS-LINE-COUNT            PIC S9(9) COMP.
           05  CARS-PERIL-CODE            PIC X(4).
           05  CARS-VESSEL-NAME           PIC X(40).
           05  CARS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARS-FILLER          PIC X(24).
