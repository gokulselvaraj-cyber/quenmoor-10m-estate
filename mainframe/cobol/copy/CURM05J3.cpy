      * ==================================================================
      * COPYBOOK : CURM05J3 - EMEA1MARINE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURM05J3.
           05  CURM-REC-TYPE        PIC X(2).
           05  CURM-CURRENCY-NO           PIC X(12).
           05  CURM-MARINE-REF            PIC X(12).
           05  CURM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURM-BROKER-REF            PIC X(14).
           05  CURM-PRIORITY              PIC S9(9) COMP.
           05  CURM-SURVEYOR-REF          PIC X(12).
           05  CURM-LINE-COUNT            PIC S9(9) COMP.
           05  CURM-EXPIRY-DATE           PIC 9(8).
           05  CURM-EXPIRY-DATE-R REDEFINES CURM-EXPIRY-DATE.
               10  CURM-YYYY  PIC 9(4).
               10  CURM-MM    PIC 99.
               10  CURM-DD    PIC 99.
           05  CURM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURM-CREATED-TS            PIC X(26).
           05  CURM-PORT-OF-LOADING       PIC X(5).
           05  CURM-CURRENCY-CODE         PIC X(3).
           05  CURM-FILLER          PIC X(31).
