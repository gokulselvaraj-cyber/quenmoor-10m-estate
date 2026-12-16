      * ==================================================================
      * COPYBOOK : POLI03H0 - GULF INLAND POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLI03H0.
           05  POLI-REC-TYPE        PIC X(2).
           05  POLI-POLICY-NO             PIC X(12).
           05  POLI-INLAND-REF            PIC X(10).
           05  POLI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLI-COUNTRY-CODE          PIC X(2).
           05  POLI-TREATY-REF            PIC X(12).
           05  POLI-CURRENCY-CODE         PIC X(3).
           05  POLI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLI-PORT-OF-LOADING       PIC X(5).
           05  POLI-UPDATED-TS            PIC X(26).
           05  POLI-SURVEYOR-REF          PIC X(12).
           05  POLI-SETTLEMENT-DATE       PIC 9(8).
           05  POLI-SETTLEMENT-DATE-R REDEFINES POLI-SETTLEMENT-DATE.
               10  POLI-YYYY  PIC 9(4).
               10  POLI-MM    PIC 99.
               10  POLI-DD    PIC 99.
           05  POLI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLI-FILLER          PIC X(28).
