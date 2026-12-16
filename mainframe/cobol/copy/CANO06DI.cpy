      * ==================================================================
      * COPYBOOK : CANO06DI - AMER1OFFSHORE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANO06DI.
           05  CANO-REC-TYPE        PIC X(2).
           05  CANO-CANCELLATION-NO       PIC X(12).
           05  CANO-OFFSHORE-REF          PIC X(12).
           05  CANO-EFFECTIVE-DATE        PIC 9(8).
           05  CANO-EFFECTIVE-DATE-R REDEFINES CANO-EFFECTIVE-DATE.
               10  CANO-YYYY  PIC 9(4).
               10  CANO-MM    PIC 99.
               10  CANO-DD    PIC 99.
           05  CANO-CURRENCY-CODE         PIC X(3).
           05  CANO-PRIORITY              PIC S9(9) COMP.
           05  CANO-PORT-OF-DISCHARGE     PIC X(5).
           05  CANO-SURVEYOR-REF          PIC X(12).
           05  CANO-REMARKS               PIC X(120).
           05  CANO-CREATED-BY            PIC X(12).
           05  CANO-TREATY-REF            PIC X(12).
           05  CANO-UPDATED-TS            PIC X(26).
           05  CANO-EXPIRY-DATE           PIC 9(8).
           05  CANO-EXPIRY-DATE-R REDEFINES CANO-EXPIRY-DATE.
               10  CANO-YYYY  PIC 9(4).
               10  CANO-MM    PIC 99.
               10  CANO-DD    PIC 99.
           05  CANO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANO-FILLER          PIC X(22).
