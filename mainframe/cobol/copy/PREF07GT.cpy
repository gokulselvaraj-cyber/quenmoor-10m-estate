      * ==================================================================
      * COPYBOOK : PREF07GT - IBERIA1FLEET PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREF07GT.
           05  PREF-REC-TYPE        PIC X(2).
           05  PREF-PREMIUM-NO            PIC X(12).
           05  PREF-FLEET-REF             PIC X(16).
           05  PREF-CURRENCY-CODE         PIC X(3).
           05  PREF-CARGO-CLASS           PIC X(4).
           05  PREF-BROKER-REF            PIC X(14).
           05  PREF-PORT-OF-DISCHARGE     PIC X(5).
           05  PREF-LINE-COUNT            PIC S9(9) COMP.
           05  PREF-VOYAGE-REF            PIC X(16).
           05  PREF-PRIORITY              PIC S9(9) COMP.
           05  PREF-EXPIRY-DATE           PIC 9(8).
           05  PREF-EXPIRY-DATE-R REDEFINES PREF-EXPIRY-DATE.
               10  PREF-YYYY  PIC 9(4).
               10  PREF-MM    PIC 99.
               10  PREF-DD    PIC 99.
           05  PREF-SURVEYOR-REF          PIC X(12).
           05  PREF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREF-APPROVED-FLAG         PIC X.
           05  PREF-QUANTITY              PIC S9(9) COMP.
           05  PREF-FILLER          PIC X(21).
