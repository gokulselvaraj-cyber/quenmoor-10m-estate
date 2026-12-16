      * ==================================================================
      * COPYBOOK : PREF06CT - AMER1FLEET PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREF06CT.
           05  PREF-REC-TYPE        PIC X(2).
           05  PREF-PREMIUM-NO            PIC X(12).
           05  PREF-FLEET-REF             PIC X(12).
           05  PREF-CANCELLED-FLAG        PIC X.
           05  PREF-PORT-OF-DISCHARGE     PIC X(5).
           05  PREF-VOYAGE-REF            PIC X(16).
           05  PREF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREF-REMARKS               PIC X(120).
           05  PREF-LINE-COUNT            PIC S9(9) COMP.
           05  PREF-PERIL-CODE            PIC X(4).
           05  PREF-PRIORITY              PIC S9(9) COMP.
           05  PREF-VESSEL-NAME           PIC X(40).
           05  PREF-BROKER-REF            PIC X(14).
           05  PREF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREF-LIEN-FLAG             PIC X.
           05  PREF-FILLER          PIC X(21).
