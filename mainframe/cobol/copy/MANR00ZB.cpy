      * ==================================================================
      * COPYBOOK : MANR00ZB - EMEA REINSURANCE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANR00ZB.
           05  MANR-REC-TYPE        PIC X(2).
           05  MANR-MANIFEST-NO           PIC X(12).
           05  MANR-REINSURANCE-REF       PIC X(12).
           05  MANR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANR-PRIORITY              PIC S9(9) COMP.
           05  MANR-SETTLEMENT-DATE       PIC 9(8).
           05  MANR-SETTLEMENT-DATE-R REDEFINES MANR-SETTLEMENT-DATE.
               10  MANR-YYYY  PIC 9(4).
               10  MANR-MM    PIC 99.
               10  MANR-DD    PIC 99.
           05  MANR-INSURED-NAME          PIC X(60).
           05  MANR-LINE-COUNT            PIC S9(9) COMP.
           05  MANR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANR-PORT-OF-DISCHARGE     PIC X(5).
           05  MANR-STATUS-CODE           PIC X(3).
           05  MANR-FILLER          PIC X(39).
