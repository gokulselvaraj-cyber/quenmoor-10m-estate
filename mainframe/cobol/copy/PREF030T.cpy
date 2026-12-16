      * ==================================================================
      * COPYBOOK : PREF030T - IBERIA FLEET PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREF030T.
           05  PREF-REC-TYPE        PIC X(2).
           05  PREF-PREMIUM-NO            PIC X(12).
           05  PREF-FLEET-REF             PIC X(12).
           05  PREF-INSURED-NAME          PIC X(60).
           05  PREF-CREATED-TS            PIC X(26).
           05  PREF-PRIORITY              PIC S9(9) COMP.
           05  PREF-VOYAGE-REF            PIC X(16).
           05  PREF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREF-PERIL-CODE            PIC X(4).
           05  PREF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREF-TREATY-REF            PIC X(12).
           05  PREF-LINE-COUNT            PIC S9(9) COMP.
           05  PREF-FILLER          PIC X(21).
