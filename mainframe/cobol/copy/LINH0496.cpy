      * ==================================================================
      * COPYBOOK : LINH0496 - BALTIC HULL LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINH0496.
           05  LINH-REC-TYPE        PIC X(2).
           05  LINH-LINESLIP-NO           PIC X(12).
           05  LINH-HULL-REF              PIC X(10).
           05  LINH-REMARKS               PIC X(120).
           05  LINH-EFFECTIVE-DATE        PIC 9(8).
           05  LINH-EFFECTIVE-DATE-R REDEFINES LINH-EFFECTIVE-DATE.
               10  LINH-YYYY  PIC 9(4).
               10  LINH-MM    PIC 99.
               10  LINH-DD    PIC 99.
           05  LINH-EXPIRY-DATE           PIC 9(8).
           05  LINH-EXPIRY-DATE-R REDEFINES LINH-EXPIRY-DATE.
               10  LINH-YYYY  PIC 9(4).
               10  LINH-MM    PIC 99.
               10  LINH-DD    PIC 99.
           05  LINH-PRIORITY              PIC S9(9) COMP.
           05  LINH-CREATED-TS            PIC X(26).
           05  LINH-VOYAGE-REF            PIC X(16).
           05  LINH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINH-SETTLEMENT-DATE       PIC 9(8).
           05  LINH-SETTLEMENT-DATE-R REDEFINES LINH-SETTLEMENT-DATE.
               10  LINH-YYYY  PIC 9(4).
               10  LINH-MM    PIC 99.
               10  LINH-DD    PIC 99.
           05  LINH-SURVEYOR-REF          PIC X(12).
           05  LINH-PORT-OF-DISCHARGE     PIC X(5).
           05  LINH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINH-FILLER          PIC X(34).
