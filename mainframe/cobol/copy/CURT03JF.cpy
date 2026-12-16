      * ==================================================================
      * COPYBOOK : CURT03JF - GULF TRANSIT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURT03JF.
           05  CURT-REC-TYPE        PIC X(2).
           05  CURT-CURRENCY-NO           PIC X(12).
           05  CURT-TRANSIT-REF           PIC X(12).
           05  CURT-LINE-COUNT            PIC S9(9) COMP.
           05  CURT-PRIORITY              PIC S9(9) COMP.
           05  CURT-COUNTRY-CODE          PIC X(2).
           05  CURT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURT-CONTACT-EMAIL         PIC X(80).
           05  CURT-EFFECTIVE-DATE        PIC 9(8).
           05  CURT-EFFECTIVE-DATE-R REDEFINES CURT-EFFECTIVE-DATE.
               10  CURT-YYYY  PIC 9(4).
               10  CURT-MM    PIC 99.
               10  CURT-DD    PIC 99.
           05  CURT-PORT-OF-LOADING       PIC X(5).
           05  CURT-FILLER          PIC X(19).
