      * ==================================================================
      * COPYBOOK : BINF06ZG - NORDIC1FLEET BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINF06ZG.
           05  BINF-REC-TYPE        PIC X(2).
           05  BINF-BINDER-NO             PIC X(12).
           05  BINF-FLEET-REF             PIC X(16).
           05  BINF-SURVEYOR-REF          PIC X(12).
           05  BINF-LIEN-FLAG             PIC X.
           05  BINF-APPROVED-FLAG         PIC X.
           05  BINF-SETTLEMENT-DATE       PIC 9(8).
           05  BINF-SETTLEMENT-DATE-R REDEFINES BINF-SETTLEMENT-DATE.
               10  BINF-YYYY  PIC 9(4).
               10  BINF-MM    PIC 99.
               10  BINF-DD    PIC 99.
           05  BINF-REMARKS               PIC X(120).
           05  BINF-CANCELLED-FLAG        PIC X.
           05  BINF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINF-PERIL-CODE            PIC X(4).
           05  BINF-CURRENCY-CODE         PIC X(3).
           05  BINF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINF-PORT-OF-LOADING       PIC X(5).
           05  BINF-FILLER          PIC X(20).
