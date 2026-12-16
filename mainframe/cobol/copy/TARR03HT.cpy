      * ==================================================================
      * COPYBOOK : TARR03HT - GULF REINSURANCE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARR03HT.
           05  TARR-REC-TYPE        PIC X(2).
           05  TARR-TARIFF-NO             PIC X(12).
           05  TARR-REINSURANCE-REF       PIC X(10).
           05  TARR-EXPIRY-DATE           PIC 9(8).
           05  TARR-EXPIRY-DATE-R REDEFINES TARR-EXPIRY-DATE.
               10  TARR-YYYY  PIC 9(4).
               10  TARR-MM    PIC 99.
               10  TARR-DD    PIC 99.
           05  TARR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARR-CREATED-TS            PIC X(26).
           05  TARR-VESSEL-NAME           PIC X(40).
           05  TARR-PERIL-CODE            PIC X(4).
           05  TARR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARR-BROKER-REF            PIC X(14).
           05  TARR-FILLER          PIC X(33).
