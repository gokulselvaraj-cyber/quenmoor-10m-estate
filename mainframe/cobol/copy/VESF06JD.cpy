      * ==================================================================
      * COPYBOOK : VESF06JD - AMER1FLEET VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESF06JD.
           05  VESF-REC-TYPE        PIC X(2).
           05  VESF-VESSEL-NO             PIC X(12).
           05  VESF-FLEET-REF             PIC X(10).
           05  VESF-QUANTITY              PIC S9(9) COMP.
           05  VESF-EFFECTIVE-DATE        PIC 9(8).
           05  VESF-EFFECTIVE-DATE-R REDEFINES VESF-EFFECTIVE-DATE.
               10  VESF-YYYY  PIC 9(4).
               10  VESF-MM    PIC 99.
               10  VESF-DD    PIC 99.
           05  VESF-UPDATED-TS            PIC X(26).
           05  VESF-INSURED-NAME          PIC X(60).
           05  VESF-VESSEL-NAME           PIC X(40).
           05  VESF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESF-COUNTRY-CODE          PIC X(2).
           05  VESF-LIEN-FLAG             PIC X.
           05  VESF-FILLER          PIC X(17).
