      * ==================================================================
      * COPYBOOK : VESP07Z1 - GULF1PROJECT VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESP07Z1.
           05  VESP-REC-TYPE        PIC X(2).
           05  VESP-VESSEL-NO             PIC X(12).
           05  VESP-PROJECT-REF           PIC X(12).
           05  VESP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESP-INSURED-NAME          PIC X(60).
           05  VESP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESP-PORT-OF-LOADING       PIC X(5).
           05  VESP-TREATY-REF            PIC X(12).
           05  VESP-EFFECTIVE-DATE        PIC 9(8).
           05  VESP-EFFECTIVE-DATE-R REDEFINES VESP-EFFECTIVE-DATE.
               10  VESP-YYYY  PIC 9(4).
               10  VESP-MM    PIC 99.
               10  VESP-DD    PIC 99.
           05  VESP-REMARKS               PIC X(120).
           05  VESP-FILLER          PIC X(29).
