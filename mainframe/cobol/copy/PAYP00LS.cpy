      * ==================================================================
      * COPYBOOK : PAYP00LS - EMEA PROJECT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYP00LS.
           05  PAYP-REC-TYPE        PIC X(2).
           05  PAYP-PAYMENT-NO            PIC X(12).
           05  PAYP-PROJECT-REF           PIC X(16).
           05  PAYP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYP-EXPIRY-DATE           PIC 9(8).
           05  PAYP-EXPIRY-DATE-R REDEFINES PAYP-EXPIRY-DATE.
               10  PAYP-YYYY  PIC 9(4).
               10  PAYP-MM    PIC 99.
               10  PAYP-DD    PIC 99.
           05  PAYP-PORT-OF-LOADING       PIC X(5).
           05  PAYP-BROKER-REF            PIC X(14).
           05  PAYP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYP-COUNTRY-CODE          PIC X(2).
           05  PAYP-EFFECTIVE-DATE        PIC 9(8).
           05  PAYP-EFFECTIVE-DATE-R REDEFINES PAYP-EFFECTIVE-DATE.
               10  PAYP-YYYY  PIC 9(4).
               10  PAYP-MM    PIC 99.
               10  PAYP-DD    PIC 99.
           05  PAYP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYP-REMARKS               PIC X(120).
           05  PAYP-CURRENCY-CODE         PIC X(3).
           05  PAYP-FILLER          PIC X(32).
