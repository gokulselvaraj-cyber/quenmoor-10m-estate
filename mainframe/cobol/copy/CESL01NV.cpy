      * ==================================================================
      * COPYBOOK : CESL01NV - APAC LIABILITY CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESL01NV.
           05  CESL-REC-TYPE        PIC X(2).
           05  CESL-CESSION-NO            PIC X(12).
           05  CESL-LIABILITY-REF         PIC X(16).
           05  CESL-REMARKS               PIC X(120).
           05  CESL-LINE-COUNT            PIC S9(9) COMP.
           05  CESL-PERIL-CODE            PIC X(4).
           05  CESL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESL-PORT-OF-DISCHARGE     PIC X(5).
           05  CESL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESL-BROKER-REF            PIC X(14).
           05  CESL-SETTLEMENT-DATE       PIC 9(8).
           05  CESL-SETTLEMENT-DATE-R REDEFINES CESL-SETTLEMENT-DATE.
               10  CESL-YYYY  PIC 9(4).
               10  CESL-MM    PIC 99.
               10  CESL-DD    PIC 99.
           05  CESL-COUNTRY-CODE          PIC X(2).
           05  CESL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESL-CURRENCY-CODE         PIC X(3).
           05  CESL-FILLER          PIC X(35).
