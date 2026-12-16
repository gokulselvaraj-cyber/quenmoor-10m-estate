      * ==================================================================
      * COPYBOOK : LINO05TU - APAC1OFFSHORE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINO05TU.
           05  LINO-REC-TYPE        PIC X(2).
           05  LINO-LINESLIP-NO           PIC X(12).
           05  LINO-OFFSHORE-REF          PIC X(12).
           05  LINO-EXPIRY-DATE           PIC 9(8).
           05  LINO-EXPIRY-DATE-R REDEFINES LINO-EXPIRY-DATE.
               10  LINO-YYYY  PIC 9(4).
               10  LINO-MM    PIC 99.
               10  LINO-DD    PIC 99.
           05  LINO-PORT-OF-LOADING       PIC X(5).
           05  LINO-LINE-COUNT            PIC S9(9) COMP.
           05  LINO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINO-CREATED-BY            PIC X(12).
           05  LINO-PRIORITY              PIC S9(9) COMP.
           05  LINO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINO-VOYAGE-REF            PIC X(16).
           05  LINO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINO-CANCELLED-FLAG        PIC X.
           05  LINO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINO-FILLER          PIC X(34).
