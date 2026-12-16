      * ==================================================================
      * COPYBOOK : CESL063V - APAC1LIABILITY CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESL063V.
           05  CESL-REC-TYPE        PIC X(2).
           05  CESL-CESSION-NO            PIC X(12).
           05  CESL-LIABILITY-REF         PIC X(12).
           05  CESL-PERIL-CODE            PIC X(4).
           05  CESL-SETTLEMENT-DATE       PIC 9(8).
           05  CESL-SETTLEMENT-DATE-R REDEFINES CESL-SETTLEMENT-DATE.
               10  CESL-YYYY  PIC 9(4).
               10  CESL-MM    PIC 99.
               10  CESL-DD    PIC 99.
           05  CESL-INSURED-NAME          PIC X(60).
           05  CESL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESL-COUNTRY-CODE          PIC X(2).
           05  CESL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESL-FILLER          PIC X(35).
