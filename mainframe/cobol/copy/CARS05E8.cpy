      * ==================================================================
      * COPYBOOK : CARS05E8 - EMEA1STORAGE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARS05E8.
           05  CARS-REC-TYPE        PIC X(2).
           05  CARS-CARRIER-NO            PIC X(12).
           05  CARS-STORAGE-REF           PIC X(10).
           05  CARS-CANCELLED-FLAG        PIC X.
           05  CARS-EXPIRY-DATE           PIC 9(8).
           05  CARS-EXPIRY-DATE-R REDEFINES CARS-EXPIRY-DATE.
               10  CARS-YYYY  PIC 9(4).
               10  CARS-MM    PIC 99.
               10  CARS-DD    PIC 99.
           05  CARS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARS-VESSEL-NAME           PIC X(40).
           05  CARS-VOYAGE-REF            PIC X(16).
           05  CARS-CREATED-TS            PIC X(26).
           05  CARS-PRIORITY              PIC S9(9) COMP.
           05  CARS-CARGO-CLASS           PIC X(4).
           05  CARS-FILLER          PIC X(24).
