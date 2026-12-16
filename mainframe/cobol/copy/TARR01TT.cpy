      * ==================================================================
      * COPYBOOK : TARR01TT - AMER REINSURANCE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARR01TT.
           05  TARR-REC-TYPE        PIC X(2).
           05  TARR-TARIFF-NO             PIC X(12).
           05  TARR-REINSURANCE-REF       PIC X(12).
           05  TARR-APPROVED-FLAG         PIC X.
           05  TARR-CONTACT-EMAIL         PIC X(80).
           05  TARR-SETTLEMENT-DATE       PIC 9(8).
           05  TARR-SETTLEMENT-DATE-R REDEFINES TARR-SETTLEMENT-DATE.
               10  TARR-YYYY  PIC 9(4).
               10  TARR-MM    PIC 99.
               10  TARR-DD    PIC 99.
           05  TARR-TREATY-REF            PIC X(12).
           05  TARR-PRIORITY              PIC S9(9) COMP.
           05  TARR-VOYAGE-REF            PIC X(16).
           05  TARR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARR-LINE-COUNT            PIC S9(9) COMP.
           05  TARR-INSURED-NAME          PIC X(60).
           05  TARR-FILLER          PIC X(33).
