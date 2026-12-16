      * ==================================================================
      * COPYBOOK : SHIL06HM - AMER1LIABILITY SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIL06HM.
           05  SHIL-REC-TYPE        PIC X(2).
           05  SHIL-SHIPMENT-NO           PIC X(12).
           05  SHIL-LIABILITY-REF         PIC X(16).
           05  SHIL-SURVEYOR-REF          PIC X(12).
           05  SHIL-LINE-COUNT            PIC S9(9) COMP.
           05  SHIL-INSURED-NAME          PIC X(60).
           05  SHIL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIL-REMARKS               PIC X(120).
           05  SHIL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIL-EXPIRY-DATE           PIC 9(8).
           05  SHIL-EXPIRY-DATE-R REDEFINES SHIL-EXPIRY-DATE.
               10  SHIL-YYYY  PIC 9(4).
               10  SHIL-MM    PIC 99.
               10  SHIL-DD    PIC 99.
           05  SHIL-EFFECTIVE-DATE        PIC 9(8).
           05  SHIL-EFFECTIVE-DATE-R REDEFINES SHIL-EFFECTIVE-DATE.
               10  SHIL-YYYY  PIC 9(4).
               10  SHIL-MM    PIC 99.
               10  SHIL-DD    PIC 99.
           05  SHIL-FILLER          PIC X(26).
