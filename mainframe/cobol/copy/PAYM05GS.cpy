      * ==================================================================
      * COPYBOOK : PAYM05GS - EMEA1MARINE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYM05GS.
           05  PAYM-REC-TYPE        PIC X(2).
           05  PAYM-PAYMENT-NO            PIC X(12).
           05  PAYM-MARINE-REF            PIC X(16).
           05  PAYM-APPROVED-FLAG         PIC X.
           05  PAYM-CURRENCY-CODE         PIC X(3).
           05  PAYM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYM-EXPIRY-DATE           PIC 9(8).
           05  PAYM-EXPIRY-DATE-R REDEFINES PAYM-EXPIRY-DATE.
               10  PAYM-YYYY  PIC 9(4).
               10  PAYM-MM    PIC 99.
               10  PAYM-DD    PIC 99.
           05  PAYM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYM-PRIORITY              PIC S9(9) COMP.
           05  PAYM-REMARKS               PIC X(120).
           05  PAYM-CREATED-TS            PIC X(26).
           05  PAYM-FILLER          PIC X(20).
