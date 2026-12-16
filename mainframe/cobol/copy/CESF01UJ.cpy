      * ==================================================================
      * COPYBOOK : CESF01UJ - AMER FLEET CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESF01UJ.
           05  CESF-REC-TYPE        PIC X(2).
           05  CESF-CESSION-NO            PIC X(12).
           05  CESF-FLEET-REF             PIC X(16).
           05  CESF-EXPIRY-DATE           PIC 9(8).
           05  CESF-EXPIRY-DATE-R REDEFINES CESF-EXPIRY-DATE.
               10  CESF-YYYY  PIC 9(4).
               10  CESF-MM    PIC 99.
               10  CESF-DD    PIC 99.
           05  CESF-CREATED-TS            PIC X(26).
           05  CESF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESF-STATUS-CODE           PIC X(3).
           05  CESF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESF-COUNTRY-CODE          PIC X(2).
           05  CESF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESF-LINE-COUNT            PIC S9(9) COMP.
           05  CESF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESF-INSURED-NAME          PIC X(60).
           05  CESF-PERIL-CODE            PIC X(4).
           05  CESF-FILLER          PIC X(35).
