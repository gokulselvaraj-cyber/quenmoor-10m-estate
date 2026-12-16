      * ==================================================================
      * COPYBOOK : PREF06WT - NORDIC1FLEET PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREF06WT.
           05  PREF-REC-TYPE        PIC X(2).
           05  PREF-PREMIUM-NO            PIC X(12).
           05  PREF-FLEET-REF             PIC X(10).
           05  PREF-CONTACT-EMAIL         PIC X(80).
           05  PREF-SETTLEMENT-DATE       PIC 9(8).
           05  PREF-SETTLEMENT-DATE-R REDEFINES PREF-SETTLEMENT-DATE.
               10  PREF-YYYY  PIC 9(4).
               10  PREF-MM    PIC 99.
               10  PREF-DD    PIC 99.
           05  PREF-VOYAGE-REF            PIC X(16).
           05  PREF-INSURED-NAME          PIC X(60).
           05  PREF-CARGO-CLASS           PIC X(4).
           05  PREF-REMARKS               PIC X(120).
           05  PREF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREF-PORT-OF-LOADING       PIC X(5).
           05  PREF-VESSEL-NAME           PIC X(40).
           05  PREF-EFFECTIVE-DATE        PIC 9(8).
           05  PREF-EFFECTIVE-DATE-R REDEFINES PREF-EFFECTIVE-DATE.
               10  PREF-YYYY  PIC 9(4).
               10  PREF-MM    PIC 99.
               10  PREF-DD    PIC 99.
           05  PREF-TREATY-REF            PIC X(12).
           05  PREF-FILLER          PIC X(21).
