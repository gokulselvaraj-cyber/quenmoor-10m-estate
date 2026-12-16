      * ==================================================================
      * COPYBOOK : RESR07A7 - IBERIA1REINSURANCE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESR07A7.
           05  RESR-REC-TYPE        PIC X(2).
           05  RESR-RESERVE-NO            PIC X(12).
           05  RESR-REINSURANCE-REF       PIC X(16).
           05  RESR-SETTLEMENT-DATE       PIC 9(8).
           05  RESR-SETTLEMENT-DATE-R REDEFINES RESR-SETTLEMENT-DATE.
               10  RESR-YYYY  PIC 9(4).
               10  RESR-MM    PIC 99.
               10  RESR-DD    PIC 99.
           05  RESR-PRIORITY              PIC S9(9) COMP.
           05  RESR-LIEN-FLAG             PIC X.
           05  RESR-EFFECTIVE-DATE        PIC 9(8).
           05  RESR-EFFECTIVE-DATE-R REDEFINES RESR-EFFECTIVE-DATE.
               10  RESR-YYYY  PIC 9(4).
               10  RESR-MM    PIC 99.
               10  RESR-DD    PIC 99.
           05  RESR-UPDATED-TS            PIC X(26).
           05  RESR-REMARKS               PIC X(120).
           05  RESR-CONTACT-EMAIL         PIC X(80).
           05  RESR-COUNTRY-CODE          PIC X(2).
           05  RESR-INSURED-NAME          PIC X(60).
           05  RESR-SURVEYOR-REF          PIC X(12).
           05  RESR-PORT-OF-DISCHARGE     PIC X(5).
           05  RESR-FILLER          PIC X(23).
