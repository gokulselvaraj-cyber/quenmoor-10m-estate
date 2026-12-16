      * ==================================================================
      * COPYBOOK : ADJR0332 - IBERIA REINSURANCE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJR0332.
           05  ADJR-REC-TYPE        PIC X(2).
           05  ADJR-ADJUSTER-NO           PIC X(12).
           05  ADJR-REINSURANCE-REF       PIC X(12).
           05  ADJR-EFFECTIVE-DATE        PIC 9(8).
           05  ADJR-EFFECTIVE-DATE-R REDEFINES ADJR-EFFECTIVE-DATE.
               10  ADJR-YYYY  PIC 9(4).
               10  ADJR-MM    PIC 99.
               10  ADJR-DD    PIC 99.
           05  ADJR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJR-STATUS-CODE           PIC X(3).
           05  ADJR-TREATY-REF            PIC X(12).
           05  ADJR-SETTLEMENT-DATE       PIC 9(8).
           05  ADJR-SETTLEMENT-DATE-R REDEFINES ADJR-SETTLEMENT-DATE.
               10  ADJR-YYYY  PIC 9(4).
               10  ADJR-MM    PIC 99.
               10  ADJR-DD    PIC 99.
           05  ADJR-LINE-COUNT            PIC S9(9) COMP.
           05  ADJR-CONTACT-EMAIL         PIC X(80).
           05  ADJR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJR-PRIORITY              PIC S9(9) COMP.
           05  ADJR-FILLER          PIC X(30).
