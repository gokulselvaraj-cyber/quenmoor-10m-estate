      * ==================================================================
      * COPYBOOK : MANM02XB - IBERIA MARINE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANM02XB.
           05  MANM-REC-TYPE        PIC X(2).
           05  MANM-MANIFEST-NO           PIC X(12).
           05  MANM-MARINE-REF            PIC X(16).
           05  MANM-PORT-OF-LOADING       PIC X(5).
           05  MANM-PORT-OF-DISCHARGE     PIC X(5).
           05  MANM-EFFECTIVE-DATE        PIC 9(8).
           05  MANM-EFFECTIVE-DATE-R REDEFINES MANM-EFFECTIVE-DATE.
               10  MANM-YYYY  PIC 9(4).
               10  MANM-MM    PIC 99.
               10  MANM-DD    PIC 99.
           05  MANM-VESSEL-NAME           PIC X(40).
           05  MANM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANM-LINE-COUNT            PIC S9(9) COMP.
           05  MANM-VOYAGE-REF            PIC X(16).
           05  MANM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANM-STATUS-CODE           PIC X(3).
           05  MANM-FILLER          PIC X(39).
