      * ==================================================================
      * COPYBOOK : CLAR0406 - BALTIC REINSURANCE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR0406.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAUSE-NO             PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(10).
           05  CLAR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAR-CREATED-BY            PIC X(12).
           05  CLAR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAR-SETTLEMENT-DATE       PIC 9(8).
           05  CLAR-SETTLEMENT-DATE-R REDEFINES CLAR-SETTLEMENT-DATE.
               10  CLAR-YYYY  PIC 9(4).
               10  CLAR-MM    PIC 99.
               10  CLAR-DD    PIC 99.
           05  CLAR-CURRENCY-CODE         PIC X(3).
           05  CLAR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAR-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAR-BROKER-REF            PIC X(14).
           05  CLAR-STATUS-CODE           PIC X(3).
           05  CLAR-COUNTRY-CODE          PIC X(2).
           05  CLAR-QUANTITY              PIC S9(9) COMP.
           05  CLAR-FILLER          PIC X(22).
