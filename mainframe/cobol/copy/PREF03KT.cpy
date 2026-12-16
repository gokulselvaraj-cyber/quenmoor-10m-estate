      * ==================================================================
      * COPYBOOK : PREF03KT - GULF FLEET PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREF03KT.
           05  PREF-REC-TYPE        PIC X(2).
           05  PREF-PREMIUM-NO            PIC X(12).
           05  PREF-FLEET-REF             PIC X(10).
           05  PREF-LIEN-FLAG             PIC X.
           05  PREF-PERIL-CODE            PIC X(4).
           05  PREF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREF-QUANTITY              PIC S9(9) COMP.
           05  PREF-CONTACT-EMAIL         PIC X(80).
           05  PREF-SETTLEMENT-DATE       PIC 9(8).
           05  PREF-SETTLEMENT-DATE-R REDEFINES PREF-SETTLEMENT-DATE.
               10  PREF-YYYY  PIC 9(4).
               10  PREF-MM    PIC 99.
               10  PREF-DD    PIC 99.
           05  PREF-INSURED-NAME          PIC X(60).
           05  PREF-EXPIRY-DATE           PIC 9(8).
           05  PREF-EXPIRY-DATE-R REDEFINES PREF-EXPIRY-DATE.
               10  PREF-YYYY  PIC 9(4).
               10  PREF-MM    PIC 99.
               10  PREF-DD    PIC 99.
           05  PREF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREF-FILLER          PIC X(21).
