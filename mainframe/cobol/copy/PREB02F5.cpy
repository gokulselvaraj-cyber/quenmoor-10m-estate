      * ==================================================================
      * COPYBOOK : PREB02F5 - NORDIC BROKER PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREB02F5.
           05  PREB-REC-TYPE        PIC X(2).
           05  PREB-PREMIUM-NO            PIC X(12).
           05  PREB-BROKER-REF            PIC X(16).
           05  PREB-INSURED-NAME          PIC X(60).
           05  PREB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREB-CREATED-BY            PIC X(12).
           05  PREB-PORT-OF-LOADING       PIC X(5).
           05  PREB-QUANTITY              PIC S9(9) COMP.
           05  PREB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREB-CONTACT-EMAIL         PIC X(80).
           05  PREB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREB-EXPIRY-DATE           PIC 9(8).
           05  PREB-EXPIRY-DATE-R REDEFINES PREB-EXPIRY-DATE.
               10  PREB-YYYY  PIC 9(4).
               10  PREB-MM    PIC 99.
               10  PREB-DD    PIC 99.
           05  PREB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREB-SETTLEMENT-DATE       PIC 9(8).
           05  PREB-SETTLEMENT-DATE-R REDEFINES PREB-SETTLEMENT-DATE.
               10  PREB-YYYY  PIC 9(4).
               10  PREB-MM    PIC 99.
               10  PREB-DD    PIC 99.
           05  PREB-FILLER          PIC X(33).
