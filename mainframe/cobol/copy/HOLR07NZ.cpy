      * ==================================================================
      * COPYBOOK : HOLR07NZ - IBERIA1REINSURANCE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLR07NZ.
           05  HOLR-REC-TYPE        PIC X(2).
           05  HOLR-HOLD-NO               PIC X(12).
           05  HOLR-REINSURANCE-REF       PIC X(10).
           05  HOLR-LIEN-FLAG             PIC X.
           05  HOLR-CURRENCY-CODE         PIC X(3).
           05  HOLR-CANCELLED-FLAG        PIC X.
           05  HOLR-CREATED-BY            PIC X(12).
           05  HOLR-SETTLEMENT-DATE       PIC 9(8).
           05  HOLR-SETTLEMENT-DATE-R REDEFINES HOLR-SETTLEMENT-DATE.
               10  HOLR-YYYY  PIC 9(4).
               10  HOLR-MM    PIC 99.
               10  HOLR-DD    PIC 99.
           05  HOLR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLR-INSURED-NAME          PIC X(60).
           05  HOLR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLR-BROKER-REF            PIC X(14).
           05  HOLR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLR-FILLER          PIC X(39).
