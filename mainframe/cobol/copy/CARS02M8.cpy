      * ==================================================================
      * COPYBOOK : CARS02M8 - NORDIC STORAGE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARS02M8.
           05  CARS-REC-TYPE        PIC X(2).
           05  CARS-CARRIER-NO            PIC X(12).
           05  CARS-STORAGE-REF           PIC X(10).
           05  CARS-CARGO-CLASS           PIC X(4).
           05  CARS-SURVEYOR-REF          PIC X(12).
           05  CARS-VOYAGE-REF            PIC X(16).
           05  CARS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARS-QUANTITY              PIC S9(9) COMP.
           05  CARS-LINE-COUNT            PIC S9(9) COMP.
           05  CARS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARS-BROKER-REF            PIC X(14).
           05  CARS-CREATED-BY            PIC X(12).
           05  CARS-FILLER          PIC X(24).
