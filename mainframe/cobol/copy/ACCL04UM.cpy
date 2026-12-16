      * ==================================================================
      * COPYBOOK : ACCL04UM - LEVANT LIABILITY ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCL04UM.
           05  ACCL-REC-TYPE        PIC X(2).
           05  ACCL-ACCUMULATION-NO       PIC X(12).
           05  ACCL-LIABILITY-REF         PIC X(12).
           05  ACCL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCL-EFFECTIVE-DATE        PIC 9(8).
           05  ACCL-EFFECTIVE-DATE-R REDEFINES ACCL-EFFECTIVE-DATE.
               10  ACCL-YYYY  PIC 9(4).
               10  ACCL-MM    PIC 99.
               10  ACCL-DD    PIC 99.
           05  ACCL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCL-CURRENCY-CODE         PIC X(3).
           05  ACCL-CREATED-BY            PIC X(12).
           05  ACCL-COUNTRY-CODE          PIC X(2).
           05  ACCL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCL-STATUS-CODE           PIC X(3).
           05  ACCL-CANCELLED-FLAG        PIC X.
           05  ACCL-FILLER          PIC X(38).
