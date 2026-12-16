      * ==================================================================
      * COPYBOOK : INVH060R - APAC1HULL INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVH060R.
           05  INVH-REC-TYPE        PIC X(2).
           05  INVH-INVOICE-NO            PIC X(12).
           05  INVH-HULL-REF              PIC X(16).
           05  INVH-PORT-OF-DISCHARGE     PIC X(5).
           05  INVH-INSURED-NAME          PIC X(60).
           05  INVH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVH-EFFECTIVE-DATE        PIC 9(8).
           05  INVH-EFFECTIVE-DATE-R REDEFINES INVH-EFFECTIVE-DATE.
               10  INVH-YYYY  PIC 9(4).
               10  INVH-MM    PIC 99.
               10  INVH-DD    PIC 99.
           05  INVH-VESSEL-NAME           PIC X(40).
           05  INVH-EXPIRY-DATE           PIC 9(8).
           05  INVH-EXPIRY-DATE-R REDEFINES INVH-EXPIRY-DATE.
               10  INVH-YYYY  PIC 9(4).
               10  INVH-MM    PIC 99.
               10  INVH-DD    PIC 99.
           05  INVH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVH-PORT-OF-LOADING       PIC X(5).
           05  INVH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVH-SETTLEMENT-DATE       PIC 9(8).
           05  INVH-SETTLEMENT-DATE-R REDEFINES INVH-SETTLEMENT-DATE.
               10  INVH-YYYY  PIC 9(4).
               10  INVH-MM    PIC 99.
               10  INVH-DD    PIC 99.
           05  INVH-FILLER          PIC X(19).
