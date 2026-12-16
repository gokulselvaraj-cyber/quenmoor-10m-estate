      * ==================================================================
      * COPYBOOK : CURM0773 - NORDIC1MARINE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURM0773.
           05  CURM-REC-TYPE        PIC X(2).
           05  CURM-CURRENCY-NO           PIC X(12).
           05  CURM-MARINE-REF            PIC X(12).
           05  CURM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURM-PORT-OF-LOADING       PIC X(5).
           05  CURM-REMARKS               PIC X(120).
           05  CURM-PRIORITY              PIC S9(9) COMP.
           05  CURM-EFFECTIVE-DATE        PIC 9(8).
           05  CURM-EFFECTIVE-DATE-R REDEFINES CURM-EFFECTIVE-DATE.
               10  CURM-YYYY  PIC 9(4).
               10  CURM-MM    PIC 99.
               10  CURM-DD    PIC 99.
           05  CURM-VOYAGE-REF            PIC X(16).
           05  CURM-EXPIRY-DATE           PIC 9(8).
           05  CURM-EXPIRY-DATE-R REDEFINES CURM-EXPIRY-DATE.
               10  CURM-YYYY  PIC 9(4).
               10  CURM-MM    PIC 99.
               10  CURM-DD    PIC 99.
           05  CURM-FILLER          PIC X(31).
