      * ==================================================================
      * COPYBOOK : CURR07H3 - IBERIA1REINSURANCE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURR07H3.
           05  CURR-REC-TYPE        PIC X(2).
           05  CURR-CURRENCY-NO           PIC X(12).
           05  CURR-REINSURANCE-REF       PIC X(16).
           05  CURR-REMARKS               PIC X(120).
           05  CURR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURR-EFFECTIVE-DATE        PIC 9(8).
           05  CURR-EFFECTIVE-DATE-R REDEFINES CURR-EFFECTIVE-DATE.
               10  CURR-YYYY  PIC 9(4).
               10  CURR-MM    PIC 99.
               10  CURR-DD    PIC 99.
           05  CURR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURR-BROKER-REF            PIC X(14).
           05  CURR-QUANTITY              PIC S9(9) COMP.
           05  CURR-EXPIRY-DATE           PIC 9(8).
           05  CURR-EXPIRY-DATE-R REDEFINES CURR-EXPIRY-DATE.
               10  CURR-YYYY  PIC 9(4).
               10  CURR-MM    PIC 99.
               10  CURR-DD    PIC 99.
           05  CURR-FILLER          PIC X(31).
