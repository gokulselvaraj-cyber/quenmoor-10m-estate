      * ==================================================================
      * COPYBOOK : QUOO06J2 - AMER1OFFSHORE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOO06J2.
           05  QUOO-REC-TYPE        PIC X(2).
           05  QUOO-QUOTE-NO              PIC X(12).
           05  QUOO-OFFSHORE-REF          PIC X(10).
           05  QUOO-EFFECTIVE-DATE        PIC 9(8).
           05  QUOO-EFFECTIVE-DATE-R REDEFINES QUOO-EFFECTIVE-DATE.
               10  QUOO-YYYY  PIC 9(4).
               10  QUOO-MM    PIC 99.
               10  QUOO-DD    PIC 99.
           05  QUOO-CANCELLED-FLAG        PIC X.
           05  QUOO-LIEN-FLAG             PIC X.
           05  QUOO-PERIL-CODE            PIC X(4).
           05  QUOO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOO-APPROVED-FLAG         PIC X.
           05  QUOO-PRIORITY              PIC S9(9) COMP.
           05  QUOO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOO-FILLER          PIC X(30).
