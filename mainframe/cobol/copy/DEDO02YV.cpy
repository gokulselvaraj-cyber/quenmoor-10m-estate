      * ==================================================================
      * COPYBOOK : DEDO02YV - IBERIA OFFSHORE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDO02YV.
           05  DEDO-REC-TYPE        PIC X(2).
           05  DEDO-DEDUCTIBLE-NO         PIC X(12).
           05  DEDO-OFFSHORE-REF          PIC X(12).
           05  DEDO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDO-VOYAGE-REF            PIC X(16).
           05  DEDO-PORT-OF-LOADING       PIC X(5).
           05  DEDO-CANCELLED-FLAG        PIC X.
           05  DEDO-PERIL-CODE            PIC X(4).
           05  DEDO-COUNTRY-CODE          PIC X(2).
           05  DEDO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDO-EFFECTIVE-DATE        PIC 9(8).
           05  DEDO-EFFECTIVE-DATE-R REDEFINES DEDO-EFFECTIVE-DATE.
               10  DEDO-YYYY  PIC 9(4).
               10  DEDO-MM    PIC 99.
               10  DEDO-DD    PIC 99.
           05  DEDO-LINE-COUNT            PIC S9(9) COMP.
           05  DEDO-SETTLEMENT-DATE       PIC 9(8).
           05  DEDO-SETTLEMENT-DATE-R REDEFINES DEDO-SETTLEMENT-DATE.
               10  DEDO-YYYY  PIC 9(4).
               10  DEDO-MM    PIC 99.
               10  DEDO-DD    PIC 99.
           05  DEDO-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDO-FILLER          PIC X(23).
