      * ==================================================================
      * COPYBOOK : PREF04OT - LEVANT FLEET PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREF04OT.
           05  PREF-REC-TYPE        PIC X(2).
           05  PREF-PREMIUM-NO            PIC X(12).
           05  PREF-FLEET-REF             PIC X(10).
           05  PREF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREF-REMARKS               PIC X(120).
           05  PREF-LIEN-FLAG             PIC X.
           05  PREF-PORT-OF-LOADING       PIC X(5).
           05  PREF-STATUS-CODE           PIC X(3).
           05  PREF-VOYAGE-REF            PIC X(16).
           05  PREF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREF-LINE-COUNT            PIC S9(9) COMP.
           05  PREF-SETTLEMENT-DATE       PIC 9(8).
           05  PREF-SETTLEMENT-DATE-R REDEFINES PREF-SETTLEMENT-DATE.
               10  PREF-YYYY  PIC 9(4).
               10  PREF-MM    PIC 99.
               10  PREF-DD    PIC 99.
           05  PREF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREF-PORT-OF-DISCHARGE     PIC X(5).
           05  PREF-FILLER          PIC X(21).
