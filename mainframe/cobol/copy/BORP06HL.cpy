      * ==================================================================
      * COPYBOOK : BORP06HL - AMER1PROJECT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORP06HL.
           05  BORP-REC-TYPE        PIC X(2).
           05  BORP-BORDEREAU-NO          PIC X(12).
           05  BORP-PROJECT-REF           PIC X(12).
           05  BORP-EXPIRY-DATE           PIC 9(8).
           05  BORP-EXPIRY-DATE-R REDEFINES BORP-EXPIRY-DATE.
               10  BORP-YYYY  PIC 9(4).
               10  BORP-MM    PIC 99.
               10  BORP-DD    PIC 99.
           05  BORP-UPDATED-TS            PIC X(26).
           05  BORP-STATUS-CODE           PIC X(3).
           05  BORP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORP-PERIL-CODE            PIC X(4).
           05  BORP-EFFECTIVE-DATE        PIC 9(8).
           05  BORP-EFFECTIVE-DATE-R REDEFINES BORP-EFFECTIVE-DATE.
               10  BORP-YYYY  PIC 9(4).
               10  BORP-MM    PIC 99.
               10  BORP-DD    PIC 99.
           05  BORP-CREATED-TS            PIC X(26).
           05  BORP-CURRENCY-CODE         PIC X(3).
           05  BORP-FILLER          PIC X(25).
