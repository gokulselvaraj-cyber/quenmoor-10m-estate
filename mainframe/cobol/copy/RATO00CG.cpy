      * ==================================================================
      * COPYBOOK : RATO00CG - OFFSHORE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATO00CG.
           05  RATO-REC-TYPE        PIC X(2).
           05  RATO-RATE-NO               PIC X(12).
           05  RATO-OFFSHORE-REF          PIC X(12).
           05  RATO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATO-SURVEYOR-REF          PIC X(12).
           05  RATO-PRIORITY              PIC S9(9) COMP.
           05  RATO-VESSEL-NAME           PIC X(40).
           05  RATO-PORT-OF-LOADING       PIC X(5).
           05  RATO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATO-BROKER-REF            PIC X(14).
           05  RATO-EFFECTIVE-DATE        PIC 9(8).
           05  RATO-EFFECTIVE-DATE-R REDEFINES RATO-EFFECTIVE-DATE.
               10  RATO-YYYY  PIC 9(4).
               10  RATO-MM    PIC 99.
               10  RATO-DD    PIC 99.
           05  RATO-INSURED-NAME          PIC X(60).
           05  RATO-TREATY-REF            PIC X(12).
           05  RATO-PERIL-CODE            PIC X(4).
           05  RATO-FILLER          PIC X(32).
