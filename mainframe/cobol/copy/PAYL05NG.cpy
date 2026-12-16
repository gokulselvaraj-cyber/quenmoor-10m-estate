      * ==================================================================
      * COPYBOOK : PAYL05NG - APAC1LIABILITY PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYL05NG.
           05  PAYL-REC-TYPE        PIC X(2).
           05  PAYL-PAYMENT-NO            PIC X(12).
           05  PAYL-LIABILITY-REF         PIC X(10).
           05  PAYL-COUNTRY-CODE          PIC X(2).
           05  PAYL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYL-SETTLEMENT-DATE       PIC 9(8).
           05  PAYL-SETTLEMENT-DATE-R REDEFINES PAYL-SETTLEMENT-DATE.
               10  PAYL-YYYY  PIC 9(4).
               10  PAYL-MM    PIC 99.
               10  PAYL-DD    PIC 99.
           05  PAYL-BROKER-REF            PIC X(14).
           05  PAYL-QUANTITY              PIC S9(9) COMP.
           05  PAYL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYL-FILLER          PIC X(20).
