      * ==================================================================
      * COPYBOOK : REFL03VJ - GULF LIABILITY REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFL03VJ.
           05  REFL-REC-TYPE        PIC X(2).
           05  REFL-REFERRAL-NO           PIC X(12).
           05  REFL-LIABILITY-REF         PIC X(10).
           05  REFL-SETTLEMENT-DATE       PIC 9(8).
           05  REFL-SETTLEMENT-DATE-R REDEFINES REFL-SETTLEMENT-DATE.
               10  REFL-YYYY  PIC 9(4).
               10  REFL-MM    PIC 99.
               10  REFL-DD    PIC 99.
           05  REFL-CANCELLED-FLAG        PIC X.
           05  REFL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFL-EFFECTIVE-DATE        PIC 9(8).
           05  REFL-EFFECTIVE-DATE-R REDEFINES REFL-EFFECTIVE-DATE.
               10  REFL-YYYY  PIC 9(4).
               10  REFL-MM    PIC 99.
               10  REFL-DD    PIC 99.
           05  REFL-APPROVED-FLAG         PIC X.
           05  REFL-QUANTITY              PIC S9(9) COMP.
           05  REFL-PORT-OF-DISCHARGE     PIC X(5).
           05  REFL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFL-COUNTRY-CODE          PIC X(2).
           05  REFL-CURRENCY-CODE         PIC X(3).
           05  REFL-REMARKS               PIC X(120).
           05  REFL-TREATY-REF            PIC X(12).
           05  REFL-FILLER          PIC X(23).
