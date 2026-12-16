      * ==================================================================
      * COPYBOOK : PREF058T - EMEA1FLEET PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREF058T.
           05  PREF-REC-TYPE        PIC X(2).
           05  PREF-PREMIUM-NO            PIC X(12).
           05  PREF-FLEET-REF             PIC X(16).
           05  PREF-QUANTITY              PIC S9(9) COMP.
           05  PREF-PORT-OF-DISCHARGE     PIC X(5).
           05  PREF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREF-CURRENCY-CODE         PIC X(3).
           05  PREF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREF-LINE-COUNT            PIC S9(9) COMP.
           05  PREF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREF-SETTLEMENT-DATE       PIC 9(8).
           05  PREF-SETTLEMENT-DATE-R REDEFINES PREF-SETTLEMENT-DATE.
               10  PREF-YYYY  PIC 9(4).
               10  PREF-MM    PIC 99.
               10  PREF-DD    PIC 99.
           05  PREF-INSURED-NAME          PIC X(60).
           05  PREF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREF-EFFECTIVE-DATE        PIC 9(8).
           05  PREF-EFFECTIVE-DATE-R REDEFINES PREF-EFFECTIVE-DATE.
               10  PREF-YYYY  PIC 9(4).
               10  PREF-MM    PIC 99.
               10  PREF-DD    PIC 99.
           05  PREF-FILLER          PIC X(21).
