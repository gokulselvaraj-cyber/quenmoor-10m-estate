      * ==================================================================
      * COPYBOOK : CARS0368 - IBERIA STORAGE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARS0368.
           05  CARS-REC-TYPE        PIC X(2).
           05  CARS-CARRIER-NO            PIC X(12).
           05  CARS-STORAGE-REF           PIC X(10).
           05  CARS-CREATED-BY            PIC X(12).
           05  CARS-CANCELLED-FLAG        PIC X.
           05  CARS-CONTACT-EMAIL         PIC X(80).
           05  CARS-EXPIRY-DATE           PIC 9(8).
           05  CARS-EXPIRY-DATE-R REDEFINES CARS-EXPIRY-DATE.
               10  CARS-YYYY  PIC 9(4).
               10  CARS-MM    PIC 99.
               10  CARS-DD    PIC 99.
           05  CARS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARS-QUANTITY              PIC S9(9) COMP.
           05  CARS-PORT-OF-DISCHARGE     PIC X(5).
           05  CARS-FILLER          PIC X(24).
