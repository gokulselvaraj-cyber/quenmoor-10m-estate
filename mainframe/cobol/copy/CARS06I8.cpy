      * ==================================================================
      * COPYBOOK : CARS06I8 - AMER1STORAGE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARS06I8.
           05  CARS-REC-TYPE        PIC X(2).
           05  CARS-CARRIER-NO            PIC X(12).
           05  CARS-STORAGE-REF           PIC X(10).
           05  CARS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARS-CURRENCY-CODE         PIC X(3).
           05  CARS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARS-SURVEYOR-REF          PIC X(12).
           05  CARS-SETTLEMENT-DATE       PIC 9(8).
           05  CARS-SETTLEMENT-DATE-R REDEFINES CARS-SETTLEMENT-DATE.
               10  CARS-YYYY  PIC 9(4).
               10  CARS-MM    PIC 99.
               10  CARS-DD    PIC 99.
           05  CARS-COUNTRY-CODE          PIC X(2).
           05  CARS-EXPIRY-DATE           PIC 9(8).
           05  CARS-EXPIRY-DATE-R REDEFINES CARS-EXPIRY-DATE.
               10  CARS-YYYY  PIC 9(4).
               10  CARS-MM    PIC 99.
               10  CARS-DD    PIC 99.
           05  CARS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARS-STATUS-CODE           PIC X(3).
           05  CARS-FILLER          PIC X(24).
