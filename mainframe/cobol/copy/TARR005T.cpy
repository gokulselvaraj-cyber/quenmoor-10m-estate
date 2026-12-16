      * ==================================================================
      * COPYBOOK : TARR005T - REINSURANCE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARR005T.
           05  TARR-REC-TYPE        PIC X(2).
           05  TARR-TARIFF-NO             PIC X(12).
           05  TARR-REINSURANCE-REF       PIC X(10).
           05  TARR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARR-CONTACT-EMAIL         PIC X(80).
           05  TARR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARR-CREATED-BY            PIC X(12).
           05  TARR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARR-SURVEYOR-REF          PIC X(12).
           05  TARR-FILLER          PIC X(33).
