      * ==================================================================
      * COPYBOOK : TARM07NT - IBERIA1MARINE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARM07NT.
           05  TARM-REC-TYPE        PIC X(2).
           05  TARM-TARIFF-NO             PIC X(12).
           05  TARM-MARINE-REF            PIC X(10).
           05  TARM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARM-EFFECTIVE-DATE        PIC 9(8).
           05  TARM-EFFECTIVE-DATE-R REDEFINES TARM-EFFECTIVE-DATE.
               10  TARM-YYYY  PIC 9(4).
               10  TARM-MM    PIC 99.
               10  TARM-DD    PIC 99.
           05  TARM-CREATED-BY            PIC X(12).
           05  TARM-UPDATED-TS            PIC X(26).
           05  TARM-EXPIRY-DATE           PIC 9(8).
           05  TARM-EXPIRY-DATE-R REDEFINES TARM-EXPIRY-DATE.
               10  TARM-YYYY  PIC 9(4).
               10  TARM-MM    PIC 99.
               10  TARM-DD    PIC 99.
           05  TARM-PORT-OF-DISCHARGE     PIC X(5).
           05  TARM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARM-FILLER          PIC X(33).
