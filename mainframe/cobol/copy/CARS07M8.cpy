      * ==================================================================
      * COPYBOOK : CARS07M8 - IBERIA1STORAGE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARS07M8.
           05  CARS-REC-TYPE        PIC X(2).
           05  CARS-CARRIER-NO            PIC X(12).
           05  CARS-STORAGE-REF           PIC X(16).
           05  CARS-CREATED-TS            PIC X(26).
           05  CARS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARS-SETTLEMENT-DATE       PIC 9(8).
           05  CARS-SETTLEMENT-DATE-R REDEFINES CARS-SETTLEMENT-DATE.
               10  CARS-YYYY  PIC 9(4).
               10  CARS-MM    PIC 99.
               10  CARS-DD    PIC 99.
           05  CARS-CONTACT-EMAIL         PIC X(80).
           05  CARS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARS-UPDATED-TS            PIC X(26).
           05  CARS-PORT-OF-LOADING       PIC X(5).
           05  CARS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARS-VOYAGE-REF            PIC X(16).
           05  CARS-FILLER          PIC X(24).
