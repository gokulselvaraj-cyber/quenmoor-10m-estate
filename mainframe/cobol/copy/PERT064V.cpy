      * ==================================================================
      * COPYBOOK : PERT064V - AMER1TRANSIT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERT064V.
           05  PERT-REC-TYPE        PIC X(2).
           05  PERT-PERIL-NO              PIC X(12).
           05  PERT-TRANSIT-REF           PIC X(12).
           05  PERT-CREATED-TS            PIC X(26).
           05  PERT-EFFECTIVE-DATE        PIC 9(8).
           05  PERT-EFFECTIVE-DATE-R REDEFINES PERT-EFFECTIVE-DATE.
               10  PERT-YYYY  PIC 9(4).
               10  PERT-MM    PIC 99.
               10  PERT-DD    PIC 99.
           05  PERT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERT-PERIL-CODE            PIC X(4).
           05  PERT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERT-CARGO-CLASS           PIC X(4).
           05  PERT-FILLER          PIC X(23).
