      * ==================================================================
      * COPYBOOK : CURM04F3 - BALTIC MARINE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURM04F3.
           05  CURM-REC-TYPE        PIC X(2).
           05  CURM-CURRENCY-NO           PIC X(12).
           05  CURM-MARINE-REF            PIC X(10).
           05  CURM-VOYAGE-REF            PIC X(16).
           05  CURM-PORT-OF-DISCHARGE     PIC X(5).
           05  CURM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURM-SURVEYOR-REF          PIC X(12).
           05  CURM-EFFECTIVE-DATE        PIC 9(8).
           05  CURM-EFFECTIVE-DATE-R REDEFINES CURM-EFFECTIVE-DATE.
               10  CURM-YYYY  PIC 9(4).
               10  CURM-MM    PIC 99.
               10  CURM-DD    PIC 99.
           05  CURM-CURRENCY-CODE         PIC X(3).
           05  CURM-INSURED-NAME          PIC X(60).
           05  CURM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURM-FILLER          PIC X(31).
