      * ==================================================================
      * COPYBOOK : CONO04IM - LEVANT OFFSHORE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO04IM.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONTAINER-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(16).
           05  CONO-EXPIRY-DATE           PIC 9(8).
           05  CONO-EXPIRY-DATE-R REDEFINES CONO-EXPIRY-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-LINE-COUNT            PIC S9(9) COMP.
           05  CONO-CANCELLED-FLAG        PIC X.
           05  CONO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONO-CURRENCY-CODE         PIC X(3).
           05  CONO-LIEN-FLAG             PIC X.
           05  CONO-EFFECTIVE-DATE        PIC 9(8).
           05  CONO-EFFECTIVE-DATE-R REDEFINES CONO-EFFECTIVE-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-PORT-OF-LOADING       PIC X(5).
           05  CONO-FILLER          PIC X(38).
