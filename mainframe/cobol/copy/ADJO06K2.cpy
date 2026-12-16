      * ==================================================================
      * COPYBOOK : ADJO06K2 - AMER1OFFSHORE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJO06K2.
           05  ADJO-REC-TYPE        PIC X(2).
           05  ADJO-ADJUSTER-NO           PIC X(12).
           05  ADJO-OFFSHORE-REF          PIC X(16).
           05  ADJO-CONTACT-EMAIL         PIC X(80).
           05  ADJO-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJO-COUNTRY-CODE          PIC X(2).
           05  ADJO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJO-SETTLEMENT-DATE       PIC 9(8).
           05  ADJO-SETTLEMENT-DATE-R REDEFINES ADJO-SETTLEMENT-DATE.
               10  ADJO-YYYY  PIC 9(4).
               10  ADJO-MM    PIC 99.
               10  ADJO-DD    PIC 99.
           05  ADJO-TREATY-REF            PIC X(12).
           05  ADJO-PORT-OF-LOADING       PIC X(5).
           05  ADJO-CURRENCY-CODE         PIC X(3).
           05  ADJO-FILLER          PIC X(18).
