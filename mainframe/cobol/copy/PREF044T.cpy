      * ==================================================================
      * COPYBOOK : PREF044T - BALTIC FLEET PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREF044T.
           05  PREF-REC-TYPE        PIC X(2).
           05  PREF-PREMIUM-NO            PIC X(12).
           05  PREF-FLEET-REF             PIC X(12).
           05  PREF-CREATED-BY            PIC X(12).
           05  PREF-QUANTITY              PIC S9(9) COMP.
           05  PREF-TREATY-REF            PIC X(12).
           05  PREF-LINE-COUNT            PIC S9(9) COMP.
           05  PREF-PRIORITY              PIC S9(9) COMP.
           05  PREF-CURRENCY-CODE         PIC X(3).
           05  PREF-CREATED-TS            PIC X(26).
           05  PREF-EFFECTIVE-DATE        PIC 9(8).
           05  PREF-EFFECTIVE-DATE-R REDEFINES PREF-EFFECTIVE-DATE.
               10  PREF-YYYY  PIC 9(4).
               10  PREF-MM    PIC 99.
               10  PREF-DD    PIC 99.
           05  PREF-STATUS-CODE           PIC X(3).
           05  PREF-CANCELLED-FLAG        PIC X.
           05  PREF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREF-BROKER-REF            PIC X(14).
           05  PREF-FILLER          PIC X(21).
