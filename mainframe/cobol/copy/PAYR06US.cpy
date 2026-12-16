      * ==================================================================
      * COPYBOOK : PAYR06US - NORDIC1REINSURANCE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYR06US.
           05  PAYR-REC-TYPE        PIC X(2).
           05  PAYR-PAYMENT-NO            PIC X(12).
           05  PAYR-REINSURANCE-REF       PIC X(10).
           05  PAYR-CURRENCY-CODE         PIC X(3).
           05  PAYR-CREATED-BY            PIC X(12).
           05  PAYR-CREATED-TS            PIC X(26).
           05  PAYR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYR-REMARKS               PIC X(120).
           05  PAYR-EFFECTIVE-DATE        PIC 9(8).
           05  PAYR-EFFECTIVE-DATE-R REDEFINES PAYR-EFFECTIVE-DATE.
               10  PAYR-YYYY  PIC 9(4).
               10  PAYR-MM    PIC 99.
               10  PAYR-DD    PIC 99.
           05  PAYR-BROKER-REF            PIC X(14).
           05  PAYR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYR-LIEN-FLAG             PIC X.
           05  PAYR-QUANTITY              PIC S9(9) COMP.
           05  PAYR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYR-FILLER          PIC X(20).
