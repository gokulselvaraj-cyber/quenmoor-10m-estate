      * ==================================================================
      * COPYBOOK : TARR07DT - IBERIA1REINSURANCE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARR07DT.
           05  TARR-REC-TYPE        PIC X(2).
           05  TARR-TARIFF-NO             PIC X(12).
           05  TARR-REINSURANCE-REF       PIC X(16).
           05  TARR-LINE-COUNT            PIC S9(9) COMP.
           05  TARR-CREATED-BY            PIC X(12).
           05  TARR-CANCELLED-FLAG        PIC X.
           05  TARR-COUNTRY-CODE          PIC X(2).
           05  TARR-CREATED-TS            PIC X(26).
           05  TARR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARR-INSURED-NAME          PIC X(60).
           05  TARR-TREATY-REF            PIC X(12).
           05  TARR-FILLER          PIC X(33).
