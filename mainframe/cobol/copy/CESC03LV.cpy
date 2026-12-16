      * ==================================================================
      * COPYBOOK : CESC03LV - GULF CARGO CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESC03LV.
           05  CESC-REC-TYPE        PIC X(2).
           05  CESC-CESSION-NO            PIC X(12).
           05  CESC-CARGO-REF             PIC X(12).
           05  CESC-QUANTITY              PIC S9(9) COMP.
           05  CESC-EFFECTIVE-DATE        PIC 9(8).
           05  CESC-EFFECTIVE-DATE-R REDEFINES CESC-EFFECTIVE-DATE.
               10  CESC-YYYY  PIC 9(4).
               10  CESC-MM    PIC 99.
               10  CESC-DD    PIC 99.
           05  CESC-CONTACT-EMAIL         PIC X(80).
           05  CESC-LINE-COUNT            PIC S9(9) COMP.
           05  CESC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESC-CREATED-BY            PIC X(12).
           05  CESC-PORT-OF-LOADING       PIC X(5).
           05  CESC-PORT-OF-DISCHARGE     PIC X(5).
           05  CESC-SURVEYOR-REF          PIC X(12).
           05  CESC-FILLER          PIC X(35).
