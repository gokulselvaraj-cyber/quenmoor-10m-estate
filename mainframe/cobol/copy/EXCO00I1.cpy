      * ==================================================================
      * COPYBOOK : EXCO00I1 - OFFSHORE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO00I1.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCLUSION-NO          PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(12).
           05  EXCO-CREATED-BY            PIC X(12).
           05  EXCO-CONTACT-EMAIL         PIC X(80).
           05  EXCO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCO-PERIL-CODE            PIC X(4).
           05  EXCO-INSURED-NAME          PIC X(60).
           05  EXCO-EXPIRY-DATE           PIC 9(8).
           05  EXCO-EXPIRY-DATE-R REDEFINES EXCO-EXPIRY-DATE.
               10  EXCO-YYYY  PIC 9(4).
               10  EXCO-MM    PIC 99.
               10  EXCO-DD    PIC 99.
           05  EXCO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCO-FILLER          PIC X(17).
