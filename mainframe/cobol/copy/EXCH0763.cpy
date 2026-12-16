      * ==================================================================
      * COPYBOOK : EXCH0763 - NORDIC1HULL EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH0763.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCESS-NO             PIC X(12).
           05  EXCH-HULL-REF              PIC X(12).
           05  EXCH-PRIORITY              PIC S9(9) COMP.
           05  EXCH-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCH-QUANTITY              PIC S9(9) COMP.
           05  EXCH-EFFECTIVE-DATE        PIC 9(8).
           05  EXCH-EFFECTIVE-DATE-R REDEFINES EXCH-EFFECTIVE-DATE.
               10  EXCH-YYYY  PIC 9(4).
               10  EXCH-MM    PIC 99.
               10  EXCH-DD    PIC 99.
           05  EXCH-CARGO-CLASS           PIC X(4).
           05  EXCH-APPROVED-FLAG         PIC X.
           05  EXCH-LIEN-FLAG             PIC X.
           05  EXCH-SURVEYOR-REF          PIC X(12).
           05  EXCH-COUNTRY-CODE          PIC X(2).
           05  EXCH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCH-PORT-OF-LOADING       PIC X(5).
           05  EXCH-FILLER          PIC X(19).
