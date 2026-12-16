      * ==================================================================
      * COPYBOOK : POLS01UO - AMER STORAGE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLS01UO.
           05  POLS-REC-TYPE        PIC X(2).
           05  POLS-POLICY-NO             PIC X(12).
           05  POLS-STORAGE-REF           PIC X(10).
           05  POLS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLS-CREATED-TS            PIC X(26).
           05  POLS-CURRENCY-CODE         PIC X(3).
           05  POLS-EFFECTIVE-DATE        PIC 9(8).
           05  POLS-EFFECTIVE-DATE-R REDEFINES POLS-EFFECTIVE-DATE.
               10  POLS-YYYY  PIC 9(4).
               10  POLS-MM    PIC 99.
               10  POLS-DD    PIC 99.
           05  POLS-EXPIRY-DATE           PIC 9(8).
           05  POLS-EXPIRY-DATE-R REDEFINES POLS-EXPIRY-DATE.
               10  POLS-YYYY  PIC 9(4).
               10  POLS-MM    PIC 99.
               10  POLS-DD    PIC 99.
           05  POLS-PORT-OF-DISCHARGE     PIC X(5).
           05  POLS-QUANTITY              PIC S9(9) COMP.
           05  POLS-FILLER          PIC X(16).
