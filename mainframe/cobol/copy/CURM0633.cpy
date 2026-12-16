      * ==================================================================
      * COPYBOOK : CURM0633 - APAC1MARINE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURM0633.
           05  CURM-REC-TYPE        PIC X(2).
           05  CURM-CURRENCY-NO           PIC X(12).
           05  CURM-MARINE-REF            PIC X(10).
           05  CURM-EFFECTIVE-DATE        PIC 9(8).
           05  CURM-EFFECTIVE-DATE-R REDEFINES CURM-EFFECTIVE-DATE.
               10  CURM-YYYY  PIC 9(4).
               10  CURM-MM    PIC 99.
               10  CURM-DD    PIC 99.
           05  CURM-CREATED-BY            PIC X(12).
           05  CURM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURM-QUANTITY              PIC S9(9) COMP.
           05  CURM-CONTACT-EMAIL         PIC X(80).
           05  CURM-SURVEYOR-REF          PIC X(12).
           05  CURM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURM-STATUS-CODE           PIC X(3).
           05  CURM-PRIORITY              PIC S9(9) COMP.
           05  CURM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURM-PORT-OF-LOADING       PIC X(5).
           05  CURM-FILLER          PIC X(31).
