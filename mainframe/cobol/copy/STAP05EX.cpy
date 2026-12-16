      * ==================================================================
      * COPYBOOK : STAP05EX - EMEA1PROJECT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAP05EX.
           05  STAP-REC-TYPE        PIC X(2).
           05  STAP-STATEMENT-NO          PIC X(12).
           05  STAP-PROJECT-REF           PIC X(12).
           05  STAP-QUANTITY              PIC S9(9) COMP.
           05  STAP-SETTLEMENT-DATE       PIC 9(8).
           05  STAP-SETTLEMENT-DATE-R REDEFINES STAP-SETTLEMENT-DATE.
               10  STAP-YYYY  PIC 9(4).
               10  STAP-MM    PIC 99.
               10  STAP-DD    PIC 99.
           05  STAP-PERIL-CODE            PIC X(4).
           05  STAP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAP-INSURED-NAME          PIC X(60).
           05  STAP-VESSEL-NAME           PIC X(40).
           05  STAP-UPDATED-TS            PIC X(26).
           05  STAP-CREATED-BY            PIC X(12).
           05  STAP-COUNTRY-CODE          PIC X(2).
           05  STAP-FILLER          PIC X(25).
