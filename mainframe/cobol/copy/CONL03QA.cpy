      * ==================================================================
      * COPYBOOK : CONL03QA - GULF LIABILITY CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONL03QA.
           05  CONL-REC-TYPE        PIC X(2).
           05  CONL-CONTAINER-NO          PIC X(12).
           05  CONL-LIABILITY-REF         PIC X(12).
           05  CONL-CONTACT-EMAIL         PIC X(80).
           05  CONL-SETTLEMENT-DATE       PIC 9(8).
           05  CONL-SETTLEMENT-DATE-R REDEFINES CONL-SETTLEMENT-DATE.
               10  CONL-YYYY  PIC 9(4).
               10  CONL-MM    PIC 99.
               10  CONL-DD    PIC 99.
           05  CONL-UPDATED-TS            PIC X(26).
           05  CONL-COUNTRY-CODE          PIC X(2).
           05  CONL-EXPIRY-DATE           PIC 9(8).
           05  CONL-EXPIRY-DATE-R REDEFINES CONL-EXPIRY-DATE.
               10  CONL-YYYY  PIC 9(4).
               10  CONL-MM    PIC 99.
               10  CONL-DD    PIC 99.
           05  CONL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONL-VESSEL-NAME           PIC X(40).
           05  CONL-REMARKS               PIC X(120).
           05  CONL-SURVEYOR-REF          PIC X(12).
           05  CONL-CREATED-BY            PIC X(12).
           05  CONL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONL-FILLER          PIC X(26).
