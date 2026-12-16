      * ==================================================================
      * COPYBOOK : ENDO02I5 - NORDIC OFFSHORE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDO02I5.
           05  ENDO-REC-TYPE        PIC X(2).
           05  ENDO-ENDORSEMENT-NO        PIC X(12).
           05  ENDO-OFFSHORE-REF          PIC X(16).
           05  ENDO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDO-SURVEYOR-REF          PIC X(12).
           05  ENDO-EXPIRY-DATE           PIC 9(8).
           05  ENDO-EXPIRY-DATE-R REDEFINES ENDO-EXPIRY-DATE.
               10  ENDO-YYYY  PIC 9(4).
               10  ENDO-MM    PIC 99.
               10  ENDO-DD    PIC 99.
           05  ENDO-CREATED-TS            PIC X(26).
           05  ENDO-CURRENCY-CODE         PIC X(3).
           05  ENDO-EFFECTIVE-DATE        PIC 9(8).
           05  ENDO-EFFECTIVE-DATE-R REDEFINES ENDO-EFFECTIVE-DATE.
               10  ENDO-YYYY  PIC 9(4).
               10  ENDO-MM    PIC 99.
               10  ENDO-DD    PIC 99.
           05  ENDO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDO-LINE-COUNT            PIC S9(9) COMP.
           05  ENDO-FILLER          PIC X(21).
