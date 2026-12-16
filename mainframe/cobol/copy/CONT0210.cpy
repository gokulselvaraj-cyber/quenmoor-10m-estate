      * ==================================================================
      * COPYBOOK : CONT0210 - AMER TRANSIT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONT0210.
           05  CONT-REC-TYPE        PIC X(2).
           05  CONT-CONDITION-NO          PIC X(12).
           05  CONT-TRANSIT-REF           PIC X(10).
           05  CONT-CURRENCY-CODE         PIC X(3).
           05  CONT-COUNTRY-CODE          PIC X(2).
           05  CONT-PORT-OF-DISCHARGE     PIC X(5).
           05  CONT-VOYAGE-REF            PIC X(16).
           05  CONT-EXPIRY-DATE           PIC 9(8).
           05  CONT-EXPIRY-DATE-R REDEFINES CONT-EXPIRY-DATE.
               10  CONT-YYYY  PIC 9(4).
               10  CONT-MM    PIC 99.
               10  CONT-DD    PIC 99.
           05  CONT-EFFECTIVE-DATE        PIC 9(8).
           05  CONT-EFFECTIVE-DATE-R REDEFINES CONT-EFFECTIVE-DATE.
               10  CONT-YYYY  PIC 9(4).
               10  CONT-MM    PIC 99.
               10  CONT-DD    PIC 99.
           05  CONT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONT-CARGO-CLASS           PIC X(4).
           05  CONT-FILLER          PIC X(28).
