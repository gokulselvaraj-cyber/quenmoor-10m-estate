      * ==================================================================
      * COPYBOOK : CARS0228 - AMER STORAGE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARS0228.
           05  CARS-REC-TYPE        PIC X(2).
           05  CARS-CARRIER-NO            PIC X(12).
           05  CARS-STORAGE-REF           PIC X(12).
           05  CARS-REMARKS               PIC X(120).
           05  CARS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARS-CURRENCY-CODE         PIC X(3).
           05  CARS-INSURED-NAME          PIC X(60).
           05  CARS-CREATED-TS            PIC X(26).
           05  CARS-VESSEL-NAME           PIC X(40).
           05  CARS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARS-LIEN-FLAG             PIC X.
           05  CARS-PORT-OF-LOADING       PIC X(5).
           05  CARS-SETTLEMENT-DATE       PIC 9(8).
           05  CARS-SETTLEMENT-DATE-R REDEFINES CARS-SETTLEMENT-DATE.
               10  CARS-YYYY  PIC 9(4).
               10  CARS-MM    PIC 99.
               10  CARS-DD    PIC 99.
           05  CARS-STATUS-CODE           PIC X(3).
           05  CARS-FILLER          PIC X(24).
