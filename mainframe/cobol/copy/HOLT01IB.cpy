      * ==================================================================
      * COPYBOOK : HOLT01IB - APAC TRANSIT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLT01IB.
           05  HOLT-REC-TYPE        PIC X(2).
           05  HOLT-HOLD-NO               PIC X(12).
           05  HOLT-TRANSIT-REF           PIC X(12).
           05  HOLT-APPROVED-FLAG         PIC X.
           05  HOLT-QUANTITY              PIC S9(9) COMP.
           05  HOLT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLT-CONTACT-EMAIL         PIC X(80).
           05  HOLT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLT-COUNTRY-CODE          PIC X(2).
           05  HOLT-CREATED-BY            PIC X(12).
           05  HOLT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLT-EFFECTIVE-DATE        PIC 9(8).
           05  HOLT-EFFECTIVE-DATE-R REDEFINES HOLT-EFFECTIVE-DATE.
               10  HOLT-YYYY  PIC 9(4).
               10  HOLT-MM    PIC 99.
               10  HOLT-DD    PIC 99.
           05  HOLT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLT-LIEN-FLAG             PIC X.
           05  HOLT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLT-FILLER          PIC X(27).
