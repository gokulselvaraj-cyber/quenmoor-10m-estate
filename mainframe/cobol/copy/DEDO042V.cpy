      * ==================================================================
      * COPYBOOK : DEDO042V - BALTIC OFFSHORE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDO042V.
           05  DEDO-REC-TYPE        PIC X(2).
           05  DEDO-DEDUCTIBLE-NO         PIC X(12).
           05  DEDO-OFFSHORE-REF          PIC X(10).
           05  DEDO-STATUS-CODE           PIC X(3).
           05  DEDO-LINE-COUNT            PIC S9(9) COMP.
           05  DEDO-INSURED-NAME          PIC X(60).
           05  DEDO-LIEN-FLAG             PIC X.
           05  DEDO-EXPIRY-DATE           PIC 9(8).
           05  DEDO-EXPIRY-DATE-R REDEFINES DEDO-EXPIRY-DATE.
               10  DEDO-YYYY  PIC 9(4).
               10  DEDO-MM    PIC 99.
               10  DEDO-DD    PIC 99.
           05  DEDO-SETTLEMENT-DATE       PIC 9(8).
           05  DEDO-SETTLEMENT-DATE-R REDEFINES DEDO-SETTLEMENT-DATE.
               10  DEDO-YYYY  PIC 9(4).
               10  DEDO-MM    PIC 99.
               10  DEDO-DD    PIC 99.
           05  DEDO-QUANTITY              PIC S9(9) COMP.
           05  DEDO-PERIL-CODE            PIC X(4).
           05  DEDO-CANCELLED-FLAG        PIC X.
           05  DEDO-FILLER          PIC X(23).
