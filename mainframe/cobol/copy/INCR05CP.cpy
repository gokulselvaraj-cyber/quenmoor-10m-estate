      * ==================================================================
      * COPYBOOK : INCR05CP - EMEA1REINSURANCE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCR05CP.
           05  INCR-REC-TYPE        PIC X(2).
           05  INCR-INCIDENT-NO           PIC X(12).
           05  INCR-REINSURANCE-REF       PIC X(16).
           05  INCR-INSURED-NAME          PIC X(60).
           05  INCR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCR-LINE-COUNT            PIC S9(9) COMP.
           05  INCR-CANCELLED-FLAG        PIC X.
           05  INCR-LIEN-FLAG             PIC X.
           05  INCR-TREATY-REF            PIC X(12).
           05  INCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCR-CONTACT-EMAIL         PIC X(80).
           05  INCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCR-CURRENCY-CODE         PIC X(3).
           05  INCR-UPDATED-TS            PIC X(26).
           05  INCR-EFFECTIVE-DATE        PIC 9(8).
           05  INCR-EFFECTIVE-DATE-R REDEFINES INCR-EFFECTIVE-DATE.
               10  INCR-YYYY  PIC 9(4).
               10  INCR-MM    PIC 99.
               10  INCR-DD    PIC 99.
           05  INCR-FILLER          PIC X(17).
