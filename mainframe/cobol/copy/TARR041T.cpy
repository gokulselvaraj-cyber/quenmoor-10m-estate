      * ==================================================================
      * COPYBOOK : TARR041T - BALTIC REINSURANCE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARR041T.
           05  TARR-REC-TYPE        PIC X(2).
           05  TARR-TARIFF-NO             PIC X(12).
           05  TARR-REINSURANCE-REF       PIC X(10).
           05  TARR-UPDATED-TS            PIC X(26).
           05  TARR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARR-SETTLEMENT-DATE       PIC 9(8).
           05  TARR-SETTLEMENT-DATE-R REDEFINES TARR-SETTLEMENT-DATE.
               10  TARR-YYYY  PIC 9(4).
               10  TARR-MM    PIC 99.
               10  TARR-DD    PIC 99.
           05  TARR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARR-PORT-OF-DISCHARGE     PIC X(5).
           05  TARR-STATUS-CODE           PIC X(3).
           05  TARR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARR-CURRENCY-CODE         PIC X(3).
           05  TARR-CANCELLED-FLAG        PIC X.
           05  TARR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARR-FILLER          PIC X(33).
