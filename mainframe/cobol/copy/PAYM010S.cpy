      * ==================================================================
      * COPYBOOK : PAYM010S - EMEA MARINE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYM010S.
           05  PAYM-REC-TYPE        PIC X(2).
           05  PAYM-PAYMENT-NO            PIC X(12).
           05  PAYM-MARINE-REF            PIC X(12).
           05  PAYM-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYM-PORT-OF-LOADING       PIC X(5).
           05  PAYM-QUANTITY              PIC S9(9) COMP.
           05  PAYM-SETTLEMENT-DATE       PIC 9(8).
           05  PAYM-SETTLEMENT-DATE-R REDEFINES PAYM-SETTLEMENT-DATE.
               10  PAYM-YYYY  PIC 9(4).
               10  PAYM-MM    PIC 99.
               10  PAYM-DD    PIC 99.
           05  PAYM-CANCELLED-FLAG        PIC X.
           05  PAYM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYM-FILLER          PIC X(20).
