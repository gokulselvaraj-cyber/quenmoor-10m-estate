      * ==================================================================
      * COPYBOOK : PAYR07ES - IBERIA1REINSURANCE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYR07ES.
           05  PAYR-REC-TYPE        PIC X(2).
           05  PAYR-PAYMENT-NO            PIC X(12).
           05  PAYR-REINSURANCE-REF       PIC X(12).
           05  PAYR-PORT-OF-LOADING       PIC X(5).
           05  PAYR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYR-SETTLEMENT-DATE       PIC 9(8).
           05  PAYR-SETTLEMENT-DATE-R REDEFINES PAYR-SETTLEMENT-DATE.
               10  PAYR-YYYY  PIC 9(4).
               10  PAYR-MM    PIC 99.
               10  PAYR-DD    PIC 99.
           05  PAYR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYR-LIEN-FLAG             PIC X.
           05  PAYR-FILLER          PIC X(20).
