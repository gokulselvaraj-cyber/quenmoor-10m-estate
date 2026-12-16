      * ==================================================================
      * COPYBOOK : BINF04RG - LEVANT FLEET BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINF04RG.
           05  BINF-REC-TYPE        PIC X(2).
           05  BINF-BINDER-NO             PIC X(12).
           05  BINF-FLEET-REF             PIC X(16).
           05  BINF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINF-CONTACT-EMAIL         PIC X(80).
           05  BINF-CREATED-TS            PIC X(26).
           05  BINF-QUANTITY              PIC S9(9) COMP.
           05  BINF-SETTLEMENT-DATE       PIC 9(8).
           05  BINF-SETTLEMENT-DATE-R REDEFINES BINF-SETTLEMENT-DATE.
               10  BINF-YYYY  PIC 9(4).
               10  BINF-MM    PIC 99.
               10  BINF-DD    PIC 99.
           05  BINF-INSURED-NAME          PIC X(60).
           05  BINF-PORT-OF-LOADING       PIC X(5).
           05  BINF-EXPIRY-DATE           PIC 9(8).
           05  BINF-EXPIRY-DATE-R REDEFINES BINF-EXPIRY-DATE.
               10  BINF-YYYY  PIC 9(4).
               10  BINF-MM    PIC 99.
               10  BINF-DD    PIC 99.
           05  BINF-SURVEYOR-REF          PIC X(12).
           05  BINF-REMARKS               PIC X(120).
           05  BINF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINF-CANCELLED-FLAG        PIC X.
           05  BINF-FILLER          PIC X(20).
