      * ==================================================================
      * COPYBOOK : CESF07YJ - GULF1FLEET CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESF07YJ.
           05  CESF-REC-TYPE        PIC X(2).
           05  CESF-CESSION-NO            PIC X(12).
           05  CESF-FLEET-REF             PIC X(10).
           05  CESF-EFFECTIVE-DATE        PIC 9(8).
           05  CESF-EFFECTIVE-DATE-R REDEFINES CESF-EFFECTIVE-DATE.
               10  CESF-YYYY  PIC 9(4).
               10  CESF-MM    PIC 99.
               10  CESF-DD    PIC 99.
           05  CESF-CANCELLED-FLAG        PIC X.
           05  CESF-QUANTITY              PIC S9(9) COMP.
           05  CESF-PERIL-CODE            PIC X(4).
           05  CESF-CURRENCY-CODE         PIC X(3).
           05  CESF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESF-INSURED-NAME          PIC X(60).
           05  CESF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESF-APPROVED-FLAG         PIC X.
           05  CESF-REMARKS               PIC X(120).
           05  CESF-FILLER          PIC X(35).
