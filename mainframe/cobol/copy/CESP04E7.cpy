      * ==================================================================
      * COPYBOOK : CESP04E7 - BALTIC PROJECT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESP04E7.
           05  CESP-REC-TYPE        PIC X(2).
           05  CESP-CESSION-NO            PIC X(12).
           05  CESP-PROJECT-REF           PIC X(10).
           05  CESP-SURVEYOR-REF          PIC X(12).
           05  CESP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESP-CANCELLED-FLAG        PIC X.
           05  CESP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESP-REMARKS               PIC X(120).
           05  CESP-EFFECTIVE-DATE        PIC 9(8).
           05  CESP-EFFECTIVE-DATE-R REDEFINES CESP-EFFECTIVE-DATE.
               10  CESP-YYYY  PIC 9(4).
               10  CESP-MM    PIC 99.
               10  CESP-DD    PIC 99.
           05  CESP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESP-PERIL-CODE            PIC X(4).
           05  CESP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESP-FILLER          PIC X(23).
