      * ==================================================================
      * COPYBOOK : RESR0667 - AMER1REINSURANCE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESR0667.
           05  RESR-REC-TYPE        PIC X(2).
           05  RESR-RESERVE-NO            PIC X(12).
           05  RESR-REINSURANCE-REF       PIC X(10).
           05  RESR-PERIL-CODE            PIC X(4).
           05  RESR-UPDATED-TS            PIC X(26).
           05  RESR-EFFECTIVE-DATE        PIC 9(8).
           05  RESR-EFFECTIVE-DATE-R REDEFINES RESR-EFFECTIVE-DATE.
               10  RESR-YYYY  PIC 9(4).
               10  RESR-MM    PIC 99.
               10  RESR-DD    PIC 99.
           05  RESR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESR-PORT-OF-DISCHARGE     PIC X(5).
           05  RESR-APPROVED-FLAG         PIC X.
           05  RESR-EXPIRY-DATE           PIC 9(8).
           05  RESR-EXPIRY-DATE-R REDEFINES RESR-EXPIRY-DATE.
               10  RESR-YYYY  PIC 9(4).
               10  RESR-MM    PIC 99.
               10  RESR-DD    PIC 99.
           05  RESR-CURRENCY-CODE         PIC X(3).
           05  RESR-FILLER          PIC X(23).
