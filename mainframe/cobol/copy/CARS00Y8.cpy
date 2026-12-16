      * ==================================================================
      * COPYBOOK : CARS00Y8 - EMEA STORAGE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARS00Y8.
           05  CARS-REC-TYPE        PIC X(2).
           05  CARS-CARRIER-NO            PIC X(12).
           05  CARS-STORAGE-REF           PIC X(16).
           05  CARS-CREATED-TS            PIC X(26).
           05  CARS-APPROVED-FLAG         PIC X.
           05  CARS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARS-REMARKS               PIC X(120).
           05  CARS-SURVEYOR-REF          PIC X(12).
           05  CARS-CANCELLED-FLAG        PIC X.
           05  CARS-CARGO-CLASS           PIC X(4).
           05  CARS-PORT-OF-DISCHARGE     PIC X(5).
           05  CARS-CREATED-BY            PIC X(12).
           05  CARS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARS-PORT-OF-LOADING       PIC X(5).
           05  CARS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARS-FILLER          PIC X(24).
