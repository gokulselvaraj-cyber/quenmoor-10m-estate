      * ==================================================================
      * COPYBOOK : TARR019T - APAC REINSURANCE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARR019T.
           05  TARR-REC-TYPE        PIC X(2).
           05  TARR-TARIFF-NO             PIC X(12).
           05  TARR-REINSURANCE-REF       PIC X(16).
           05  TARR-EXPIRY-DATE           PIC 9(8).
           05  TARR-EXPIRY-DATE-R REDEFINES TARR-EXPIRY-DATE.
               10  TARR-YYYY  PIC 9(4).
               10  TARR-MM    PIC 99.
               10  TARR-DD    PIC 99.
           05  TARR-LINE-COUNT            PIC S9(9) COMP.
           05  TARR-CONTACT-EMAIL         PIC X(80).
           05  TARR-SETTLEMENT-DATE       PIC 9(8).
           05  TARR-SETTLEMENT-DATE-R REDEFINES TARR-SETTLEMENT-DATE.
               10  TARR-YYYY  PIC 9(4).
               10  TARR-MM    PIC 99.
               10  TARR-DD    PIC 99.
           05  TARR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARR-SURVEYOR-REF          PIC X(12).
           05  TARR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARR-BROKER-REF            PIC X(14).
           05  TARR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARR-FILLER          PIC X(33).
