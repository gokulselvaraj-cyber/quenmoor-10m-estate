      * ==================================================================
      * COPYBOOK : RECM01UN - AMER MARINE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM01UN.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECONCILIATION-NO     PIC X(12).
           05  RECM-MARINE-REF            PIC X(12).
           05  RECM-EFFECTIVE-DATE        PIC 9(8).
           05  RECM-EFFECTIVE-DATE-R REDEFINES RECM-EFFECTIVE-DATE.
               10  RECM-YYYY  PIC 9(4).
               10  RECM-MM    PIC 99.
               10  RECM-DD    PIC 99.
           05  RECM-CANCELLED-FLAG        PIC X.
           05  RECM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECM-CARGO-CLASS           PIC X(4).
           05  RECM-APPROVED-FLAG         PIC X.
           05  RECM-SURVEYOR-REF          PIC X(12).
           05  RECM-PERIL-CODE            PIC X(4).
           05  RECM-FILLER          PIC X(39).
