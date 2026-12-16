      * ==================================================================
      * COPYBOOK : PAYM024S - AMER MARINE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYM024S.
           05  PAYM-REC-TYPE        PIC X(2).
           05  PAYM-PAYMENT-NO            PIC X(12).
           05  PAYM-MARINE-REF            PIC X(12).
           05  PAYM-SETTLEMENT-DATE       PIC 9(8).
           05  PAYM-SETTLEMENT-DATE-R REDEFINES PAYM-SETTLEMENT-DATE.
               10  PAYM-YYYY  PIC 9(4).
               10  PAYM-MM    PIC 99.
               10  PAYM-DD    PIC 99.
           05  PAYM-PERIL-CODE            PIC X(4).
           05  PAYM-VESSEL-NAME           PIC X(40).
           05  PAYM-CONTACT-EMAIL         PIC X(80).
           05  PAYM-CREATED-TS            PIC X(26).
           05  PAYM-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYM-FILLER          PIC X(20).
