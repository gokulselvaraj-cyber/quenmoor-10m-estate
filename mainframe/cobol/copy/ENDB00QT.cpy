      * ==================================================================
      * COPYBOOK : ENDB00QT - EMEA BROKER ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDB00QT.
           05  ENDB-REC-TYPE        PIC X(2).
           05  ENDB-ENDORSEMENT-NO        PIC X(12).
           05  ENDB-BROKER-REF            PIC X(10).
           05  ENDB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDB-SETTLEMENT-DATE       PIC 9(8).
           05  ENDB-SETTLEMENT-DATE-R REDEFINES ENDB-SETTLEMENT-DATE.
               10  ENDB-YYYY  PIC 9(4).
               10  ENDB-MM    PIC 99.
               10  ENDB-DD    PIC 99.
           05  ENDB-CURRENCY-CODE         PIC X(3).
           05  ENDB-COUNTRY-CODE          PIC X(2).
           05  ENDB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDB-REMARKS               PIC X(120).
           05  ENDB-INSURED-NAME          PIC X(60).
           05  ENDB-EFFECTIVE-DATE        PIC 9(8).
           05  ENDB-EFFECTIVE-DATE-R REDEFINES ENDB-EFFECTIVE-DATE.
               10  ENDB-YYYY  PIC 9(4).
               10  ENDB-MM    PIC 99.
               10  ENDB-DD    PIC 99.
           05  ENDB-CONTACT-EMAIL         PIC X(80).
           05  ENDB-FILLER          PIC X(21).
