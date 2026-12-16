      * ==================================================================
      * COPYBOOK : PRET05NT - APAC1TRANSIT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRET05NT.
           05  PRET-REC-TYPE        PIC X(2).
           05  PRET-PREMIUM-NO            PIC X(12).
           05  PRET-TRANSIT-REF           PIC X(10).
           05  PRET-PRIORITY              PIC S9(9) COMP.
           05  PRET-PORT-OF-LOADING       PIC X(5).
           05  PRET-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PRET-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PRET-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PRET-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PRET-SETTLEMENT-DATE       PIC 9(8).
           05  PRET-SETTLEMENT-DATE-R REDEFINES PRET-SETTLEMENT-DATE.
               10  PRET-YYYY  PIC 9(4).
               10  PRET-MM    PIC 99.
               10  PRET-DD    PIC 99.
           05  PRET-FILLER          PIC X(33).
