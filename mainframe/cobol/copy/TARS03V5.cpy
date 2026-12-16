      * ==================================================================
      * COPYBOOK : TARS03V5 - GULF STORAGE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARS03V5.
           05  TARS-REC-TYPE        PIC X(2).
           05  TARS-TARIFF-NO             PIC X(12).
           05  TARS-STORAGE-REF           PIC X(16).
           05  TARS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARS-EFFECTIVE-DATE        PIC 9(8).
           05  TARS-EFFECTIVE-DATE-R REDEFINES TARS-EFFECTIVE-DATE.
               10  TARS-YYYY  PIC 9(4).
               10  TARS-MM    PIC 99.
               10  TARS-DD    PIC 99.
           05  TARS-CONTACT-EMAIL         PIC X(80).
           05  TARS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARS-SURVEYOR-REF          PIC X(12).
           05  TARS-VESSEL-NAME           PIC X(40).
           05  TARS-PRIORITY              PIC S9(9) COMP.
           05  TARS-FILLER          PIC X(33).
