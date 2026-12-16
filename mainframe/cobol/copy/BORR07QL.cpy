      * ==================================================================
      * COPYBOOK : BORR07QL - IBERIA1REINSURANCE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORR07QL.
           05  BORR-REC-TYPE        PIC X(2).
           05  BORR-BORDEREAU-NO          PIC X(12).
           05  BORR-REINSURANCE-REF       PIC X(12).
           05  BORR-LINE-COUNT            PIC S9(9) COMP.
           05  BORR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORR-CONTACT-EMAIL         PIC X(80).
           05  BORR-CURRENCY-CODE         PIC X(3).
           05  BORR-SURVEYOR-REF          PIC X(12).
           05  BORR-SETTLEMENT-DATE       PIC 9(8).
           05  BORR-SETTLEMENT-DATE-R REDEFINES BORR-SETTLEMENT-DATE.
               10  BORR-YYYY  PIC 9(4).
               10  BORR-MM    PIC 99.
               10  BORR-DD    PIC 99.
           05  BORR-INSURED-NAME          PIC X(60).
           05  BORR-FILLER          PIC X(37).
