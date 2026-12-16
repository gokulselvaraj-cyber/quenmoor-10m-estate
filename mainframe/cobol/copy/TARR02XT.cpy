      * ==================================================================
      * COPYBOOK : TARR02XT - IBERIA REINSURANCE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARR02XT.
           05  TARR-REC-TYPE        PIC X(2).
           05  TARR-TARIFF-NO             PIC X(12).
           05  TARR-REINSURANCE-REF       PIC X(16).
           05  TARR-INSURED-NAME          PIC X(60).
           05  TARR-CREATED-TS            PIC X(26).
           05  TARR-CARGO-CLASS           PIC X(4).
           05  TARR-LIEN-FLAG             PIC X.
           05  TARR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARR-EFFECTIVE-DATE        PIC 9(8).
           05  TARR-EFFECTIVE-DATE-R REDEFINES TARR-EFFECTIVE-DATE.
               10  TARR-YYYY  PIC 9(4).
               10  TARR-MM    PIC 99.
               10  TARR-DD    PIC 99.
           05  TARR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARR-CURRENCY-CODE         PIC X(3).
           05  TARR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARR-FILLER          PIC X(33).
