      * ==================================================================
      * COPYBOOK : LIMR083E - GULF1REINSURANCE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMR083E.
           05  LIMR-REC-TYPE        PIC X(2).
           05  LIMR-LIMIT-NO              PIC X(12).
           05  LIMR-REINSURANCE-REF       PIC X(10).
           05  LIMR-CURRENCY-CODE         PIC X(3).
           05  LIMR-QUANTITY              PIC S9(9) COMP.
           05  LIMR-CONTACT-EMAIL         PIC X(80).
           05  LIMR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMR-PORT-OF-LOADING       PIC X(5).
           05  LIMR-INSURED-NAME          PIC X(60).
           05  LIMR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMR-FILLER          PIC X(18).
