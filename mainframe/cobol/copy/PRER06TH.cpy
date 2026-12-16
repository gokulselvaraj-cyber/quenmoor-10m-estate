      * ==================================================================
      * COPYBOOK : PRER06TH - NORDIC1REINSURANCE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRER06TH.
           05  PRER-REC-TYPE        PIC X(2).
           05  PRER-PREMIUM-NO            PIC X(12).
           05  PRER-REINSURANCE-REF       PIC X(12).
           05  PRER-SETTLEMENT-DATE       PIC 9(8).
           05  PRER-SETTLEMENT-DATE-R REDEFINES PRER-SETTLEMENT-DATE.
               10  PRER-YYYY  PIC 9(4).
               10  PRER-MM    PIC 99.
               10  PRER-DD    PIC 99.
           05  PRER-REMARKS               PIC X(120).
           05  PRER-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PRER-UPDATED-TS            PIC X(26).
           05  PRER-PERIL-CODE            PIC X(4).
           05  PRER-SURVEYOR-REF          PIC X(12).
           05  PRER-STATUS-CODE           PIC X(3).
           05  PRER-FILLER          PIC X(21).
