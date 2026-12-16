      * ==================================================================
      * COPYBOOK : CESF05QJ - APAC1FLEET CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESF05QJ.
           05  CESF-REC-TYPE        PIC X(2).
           05  CESF-CESSION-NO            PIC X(12).
           05  CESF-FLEET-REF             PIC X(12).
           05  CESF-COUNTRY-CODE          PIC X(2).
           05  CESF-SETTLEMENT-DATE       PIC 9(8).
           05  CESF-SETTLEMENT-DATE-R REDEFINES CESF-SETTLEMENT-DATE.
               10  CESF-YYYY  PIC 9(4).
               10  CESF-MM    PIC 99.
               10  CESF-DD    PIC 99.
           05  CESF-PRIORITY              PIC S9(9) COMP.
           05  CESF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESF-INSURED-NAME          PIC X(60).
           05  CESF-LIEN-FLAG             PIC X.
           05  CESF-CREATED-BY            PIC X(12).
           05  CESF-CONTACT-EMAIL         PIC X(80).
           05  CESF-UPDATED-TS            PIC X(26).
           05  CESF-SURVEYOR-REF          PIC X(12).
           05  CESF-APPROVED-FLAG         PIC X.
           05  CESF-FILLER          PIC X(35).
