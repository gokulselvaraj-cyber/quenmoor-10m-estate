      * ==================================================================
      * COPYBOOK : BINF01ZG - AMER FLEET BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINF01ZG.
           05  BINF-REC-TYPE        PIC X(2).
           05  BINF-BINDER-NO             PIC X(12).
           05  BINF-FLEET-REF             PIC X(12).
           05  BINF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINF-CREATED-BY            PIC X(12).
           05  BINF-CONTACT-EMAIL         PIC X(80).
           05  BINF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINF-PORT-OF-LOADING       PIC X(5).
           05  BINF-EXPIRY-DATE           PIC 9(8).
           05  BINF-EXPIRY-DATE-R REDEFINES BINF-EXPIRY-DATE.
               10  BINF-YYYY  PIC 9(4).
               10  BINF-MM    PIC 99.
               10  BINF-DD    PIC 99.
           05  BINF-QUANTITY              PIC S9(9) COMP.
           05  BINF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINF-PORT-OF-DISCHARGE     PIC X(5).
           05  BINF-FILLER          PIC X(20).
