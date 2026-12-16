      * ==================================================================
      * COPYBOOK : PAYO02JS - NORDIC OFFSHORE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYO02JS.
           05  PAYO-REC-TYPE        PIC X(2).
           05  PAYO-PAYMENT-NO            PIC X(12).
           05  PAYO-OFFSHORE-REF          PIC X(16).
           05  PAYO-SETTLEMENT-DATE       PIC 9(8).
           05  PAYO-SETTLEMENT-DATE-R REDEFINES PAYO-SETTLEMENT-DATE.
               10  PAYO-YYYY  PIC 9(4).
               10  PAYO-MM    PIC 99.
               10  PAYO-DD    PIC 99.
           05  PAYO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYO-CANCELLED-FLAG        PIC X.
           05  PAYO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYO-SURVEYOR-REF          PIC X(12).
           05  PAYO-REMARKS               PIC X(120).
           05  PAYO-VESSEL-NAME           PIC X(40).
           05  PAYO-CREATED-TS            PIC X(26).
           05  PAYO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYO-FILLER          PIC X(32).
