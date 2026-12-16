      * ==================================================================
      * COPYBOOK : CARS04U8 - LEVANT STORAGE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARS04U8.
           05  CARS-REC-TYPE        PIC X(2).
           05  CARS-CARRIER-NO            PIC X(12).
           05  CARS-STORAGE-REF           PIC X(12).
           05  CARS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARS-LINE-COUNT            PIC S9(9) COMP.
           05  CARS-VOYAGE-REF            PIC X(16).
           05  CARS-SETTLEMENT-DATE       PIC 9(8).
           05  CARS-SETTLEMENT-DATE-R REDEFINES CARS-SETTLEMENT-DATE.
               10  CARS-YYYY  PIC 9(4).
               10  CARS-MM    PIC 99.
               10  CARS-DD    PIC 99.
           05  CARS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARS-PRIORITY              PIC S9(9) COMP.
           05  CARS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARS-TREATY-REF            PIC X(12).
           05  CARS-APPROVED-FLAG         PIC X.
           05  CARS-EXPIRY-DATE           PIC 9(8).
           05  CARS-EXPIRY-DATE-R REDEFINES CARS-EXPIRY-DATE.
               10  CARS-YYYY  PIC 9(4).
               10  CARS-MM    PIC 99.
               10  CARS-DD    PIC 99.
           05  CARS-COUNTRY-CODE          PIC X(2).
           05  CARS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARS-FILLER          PIC X(24).
