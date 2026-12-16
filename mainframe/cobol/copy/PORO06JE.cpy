      * ==================================================================
      * COPYBOOK : PORO06JE - AMER1OFFSHORE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORO06JE.
           05  PORO-REC-TYPE        PIC X(2).
           05  PORO-PORT-NO               PIC X(12).
           05  PORO-OFFSHORE-REF          PIC X(10).
           05  PORO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORO-APPROVED-FLAG         PIC X.
           05  PORO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORO-EFFECTIVE-DATE        PIC 9(8).
           05  PORO-EFFECTIVE-DATE-R REDEFINES PORO-EFFECTIVE-DATE.
               10  PORO-YYYY  PIC 9(4).
               10  PORO-MM    PIC 99.
               10  PORO-DD    PIC 99.
           05  PORO-EXPIRY-DATE           PIC 9(8).
           05  PORO-EXPIRY-DATE-R REDEFINES PORO-EXPIRY-DATE.
               10  PORO-YYYY  PIC 9(4).
               10  PORO-MM    PIC 99.
               10  PORO-DD    PIC 99.
           05  PORO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORO-CREATED-TS            PIC X(26).
           05  PORO-PORT-OF-DISCHARGE     PIC X(5).
           05  PORO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORO-CURRENCY-CODE         PIC X(3).
           05  PORO-SURVEYOR-REF          PIC X(12).
           05  PORO-FILLER          PIC X(18).
