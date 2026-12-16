      * ==================================================================
      * COPYBOOK : AUDR06P8 - NORDIC1REINSURANCE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDR06P8.
           05  AUDR-REC-TYPE        PIC X(2).
           05  AUDR-AUDIT-NO              PIC X(12).
           05  AUDR-REINSURANCE-REF       PIC X(10).
           05  AUDR-TREATY-REF            PIC X(12).
           05  AUDR-EFFECTIVE-DATE        PIC 9(8).
           05  AUDR-EFFECTIVE-DATE-R REDEFINES AUDR-EFFECTIVE-DATE.
               10  AUDR-YYYY  PIC 9(4).
               10  AUDR-MM    PIC 99.
               10  AUDR-DD    PIC 99.
           05  AUDR-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDR-APPROVED-FLAG         PIC X.
           05  AUDR-PERIL-CODE            PIC X(4).
           05  AUDR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDR-EXPIRY-DATE           PIC 9(8).
           05  AUDR-EXPIRY-DATE-R REDEFINES AUDR-EXPIRY-DATE.
               10  AUDR-YYYY  PIC 9(4).
               10  AUDR-MM    PIC 99.
               10  AUDR-DD    PIC 99.
           05  AUDR-PRIORITY              PIC S9(9) COMP.
           05  AUDR-LINE-COUNT            PIC S9(9) COMP.
           05  AUDR-FILLER          PIC X(36).
