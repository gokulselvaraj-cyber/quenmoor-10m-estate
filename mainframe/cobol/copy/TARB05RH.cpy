      * ==================================================================
      * COPYBOOK : TARB05RH - APAC1BROKER TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARB05RH.
           05  TARB-REC-TYPE        PIC X(2).
           05  TARB-TARIFF-NO             PIC X(12).
           05  TARB-BROKER-REF            PIC X(12).
           05  TARB-QUANTITY              PIC S9(9) COMP.
           05  TARB-REMARKS               PIC X(120).
           05  TARB-INSURED-NAME          PIC X(60).
           05  TARB-CURRENCY-CODE         PIC X(3).
           05  TARB-STATUS-CODE           PIC X(3).
           05  TARB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARB-LIEN-FLAG             PIC X.
           05  TARB-SETTLEMENT-DATE       PIC 9(8).
           05  TARB-SETTLEMENT-DATE-R REDEFINES TARB-SETTLEMENT-DATE.
               10  TARB-YYYY  PIC 9(4).
               10  TARB-MM    PIC 99.
               10  TARB-DD    PIC 99.
           05  TARB-FILLER          PIC X(21).
