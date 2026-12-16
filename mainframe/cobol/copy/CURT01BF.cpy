      * ==================================================================
      * COPYBOOK : CURT01BF - APAC TRANSIT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURT01BF.
           05  CURT-REC-TYPE        PIC X(2).
           05  CURT-CURRENCY-NO           PIC X(12).
           05  CURT-TRANSIT-REF           PIC X(10).
           05  CURT-EXPIRY-DATE           PIC 9(8).
           05  CURT-EXPIRY-DATE-R REDEFINES CURT-EXPIRY-DATE.
               10  CURT-YYYY  PIC 9(4).
               10  CURT-MM    PIC 99.
               10  CURT-DD    PIC 99.
           05  CURT-PERIL-CODE            PIC X(4).
           05  CURT-CURRENCY-CODE         PIC X(3).
           05  CURT-SURVEYOR-REF          PIC X(12).
           05  CURT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURT-CREATED-BY            PIC X(12).
           05  CURT-TREATY-REF            PIC X(12).
           05  CURT-EFFECTIVE-DATE        PIC 9(8).
           05  CURT-EFFECTIVE-DATE-R REDEFINES CURT-EFFECTIVE-DATE.
               10  CURT-YYYY  PIC 9(4).
               10  CURT-MM    PIC 99.
               10  CURT-DD    PIC 99.
           05  CURT-FILLER          PIC X(19).
