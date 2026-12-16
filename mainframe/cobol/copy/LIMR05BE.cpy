      * ==================================================================
      * COPYBOOK : LIMR05BE - EMEA1REINSURANCE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMR05BE.
           05  LIMR-REC-TYPE        PIC X(2).
           05  LIMR-LIMIT-NO              PIC X(12).
           05  LIMR-REINSURANCE-REF       PIC X(12).
           05  LIMR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMR-CURRENCY-CODE         PIC X(3).
           05  LIMR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMR-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMR-SETTLEMENT-DATE       PIC 9(8).
           05  LIMR-SETTLEMENT-DATE-R REDEFINES LIMR-SETTLEMENT-DATE.
               10  LIMR-YYYY  PIC 9(4).
               10  LIMR-MM    PIC 99.
               10  LIMR-DD    PIC 99.
           05  LIMR-CONTACT-EMAIL         PIC X(80).
           05  LIMR-VESSEL-NAME           PIC X(40).
           05  LIMR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMR-PERIL-CODE            PIC X(4).
           05  LIMR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMR-FILLER          PIC X(18).
