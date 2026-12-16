      * ==================================================================
      * COPYBOOK : TREF053K - EMEA1FLEET TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREF053K.
           05  TREF-REC-TYPE        PIC X(2).
           05  TREF-TREATY-NO             PIC X(12).
           05  TREF-FLEET-REF             PIC X(16).
           05  TREF-EFFECTIVE-DATE        PIC 9(8).
           05  TREF-EFFECTIVE-DATE-R REDEFINES TREF-EFFECTIVE-DATE.
               10  TREF-YYYY  PIC 9(4).
               10  TREF-MM    PIC 99.
               10  TREF-DD    PIC 99.
           05  TREF-VESSEL-NAME           PIC X(40).
           05  TREF-PORT-OF-LOADING       PIC X(5).
           05  TREF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREF-CREATED-BY            PIC X(12).
           05  TREF-CARGO-CLASS           PIC X(4).
           05  TREF-QUANTITY              PIC S9(9) COMP.
           05  TREF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREF-LINE-COUNT            PIC S9(9) COMP.
           05  TREF-UPDATED-TS            PIC X(26).
           05  TREF-FILLER          PIC X(24).
