      * ==================================================================
      * COPYBOOK : TARB01BH - APAC BROKER TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARB01BH.
           05  TARB-REC-TYPE        PIC X(2).
           05  TARB-TARIFF-NO             PIC X(12).
           05  TARB-BROKER-REF            PIC X(12).
           05  TARB-EXPIRY-DATE           PIC 9(8).
           05  TARB-EXPIRY-DATE-R REDEFINES TARB-EXPIRY-DATE.
               10  TARB-YYYY  PIC 9(4).
               10  TARB-MM    PIC 99.
               10  TARB-DD    PIC 99.
           05  TARB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARB-VOYAGE-REF            PIC X(16).
           05  TARB-EFFECTIVE-DATE        PIC 9(8).
           05  TARB-EFFECTIVE-DATE-R REDEFINES TARB-EFFECTIVE-DATE.
               10  TARB-YYYY  PIC 9(4).
               10  TARB-MM    PIC 99.
               10  TARB-DD    PIC 99.
           05  TARB-COUNTRY-CODE          PIC X(2).
           05  TARB-PORT-OF-LOADING       PIC X(5).
           05  TARB-SETTLEMENT-DATE       PIC 9(8).
           05  TARB-SETTLEMENT-DATE-R REDEFINES TARB-SETTLEMENT-DATE.
               10  TARB-YYYY  PIC 9(4).
               10  TARB-MM    PIC 99.
               10  TARB-DD    PIC 99.
           05  TARB-CONTACT-EMAIL         PIC X(80).
           05  TARB-STATUS-CODE           PIC X(3).
           05  TARB-SURVEYOR-REF          PIC X(12).
           05  TARB-FILLER          PIC X(21).
