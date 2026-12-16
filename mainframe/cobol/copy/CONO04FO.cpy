      * ==================================================================
      * COPYBOOK : CONO04FO - BALTIC OFFSHORE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO04FO.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONDITION-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(12).
           05  CONO-QUANTITY              PIC S9(9) COMP.
           05  CONO-INSURED-NAME          PIC X(60).
           05  CONO-VOYAGE-REF            PIC X(16).
           05  CONO-PERIL-CODE            PIC X(4).
           05  CONO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONO-EFFECTIVE-DATE        PIC 9(8).
           05  CONO-EFFECTIVE-DATE-R REDEFINES CONO-EFFECTIVE-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONO-APPROVED-FLAG         PIC X.
           05  CONO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONO-PORT-OF-LOADING       PIC X(5).
           05  CONO-FILLER          PIC X(28).
