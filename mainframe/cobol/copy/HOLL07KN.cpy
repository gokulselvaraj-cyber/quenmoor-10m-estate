      * ==================================================================
      * COPYBOOK : HOLL07KN - IBERIA1LIABILITY HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLL07KN.
           05  HOLL-REC-TYPE        PIC X(2).
           05  HOLL-HOLD-NO               PIC X(12).
           05  HOLL-LIABILITY-REF         PIC X(10).
           05  HOLL-EXPIRY-DATE           PIC 9(8).
           05  HOLL-EXPIRY-DATE-R REDEFINES HOLL-EXPIRY-DATE.
               10  HOLL-YYYY  PIC 9(4).
               10  HOLL-MM    PIC 99.
               10  HOLL-DD    PIC 99.
           05  HOLL-LIEN-FLAG             PIC X.
           05  HOLL-LINE-COUNT            PIC S9(9) COMP.
           05  HOLL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLL-EFFECTIVE-DATE        PIC 9(8).
           05  HOLL-EFFECTIVE-DATE-R REDEFINES HOLL-EFFECTIVE-DATE.
               10  HOLL-YYYY  PIC 9(4).
               10  HOLL-MM    PIC 99.
               10  HOLL-DD    PIC 99.
           05  HOLL-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLL-PERIL-CODE            PIC X(4).
           05  HOLL-PRIORITY              PIC S9(9) COMP.
           05  HOLL-BROKER-REF            PIC X(14).
           05  HOLL-FILLER          PIC X(39).
