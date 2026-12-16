      * ==================================================================
      * COPYBOOK : TARP06OT - NORDIC1PROJECT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARP06OT.
           05  TARP-REC-TYPE        PIC X(2).
           05  TARP-TARIFF-NO             PIC X(12).
           05  TARP-PROJECT-REF           PIC X(12).
           05  TARP-LINE-COUNT            PIC S9(9) COMP.
           05  TARP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARP-REMARKS               PIC X(120).
           05  TARP-EXPIRY-DATE           PIC 9(8).
           05  TARP-EXPIRY-DATE-R REDEFINES TARP-EXPIRY-DATE.
               10  TARP-YYYY  PIC 9(4).
               10  TARP-MM    PIC 99.
               10  TARP-DD    PIC 99.
           05  TARP-CREATED-TS            PIC X(26).
           05  TARP-PRIORITY              PIC S9(9) COMP.
           05  TARP-VOYAGE-REF            PIC X(16).
           05  TARP-CURRENCY-CODE         PIC X(3).
           05  TARP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARP-UPDATED-TS            PIC X(26).
           05  TARP-INSURED-NAME          PIC X(60).
           05  TARP-COUNTRY-CODE          PIC X(2).
           05  TARP-FILLER          PIC X(21).
