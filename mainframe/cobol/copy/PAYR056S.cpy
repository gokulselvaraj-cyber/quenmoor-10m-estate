      * ==================================================================
      * COPYBOOK : PAYR056S - EMEA1REINSURANCE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYR056S.
           05  PAYR-REC-TYPE        PIC X(2).
           05  PAYR-PAYMENT-NO            PIC X(12).
           05  PAYR-REINSURANCE-REF       PIC X(16).
           05  PAYR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYR-INSURED-NAME          PIC X(60).
           05  PAYR-UPDATED-TS            PIC X(26).
           05  PAYR-STATUS-CODE           PIC X(3).
           05  PAYR-COUNTRY-CODE          PIC X(2).
           05  PAYR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYR-REMARKS               PIC X(120).
           05  PAYR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYR-EFFECTIVE-DATE        PIC 9(8).
           05  PAYR-EFFECTIVE-DATE-R REDEFINES PAYR-EFFECTIVE-DATE.
               10  PAYR-YYYY  PIC 9(4).
               10  PAYR-MM    PIC 99.
               10  PAYR-DD    PIC 99.
           05  PAYR-SURVEYOR-REF          PIC X(12).
           05  PAYR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYR-SETTLEMENT-DATE       PIC 9(8).
           05  PAYR-SETTLEMENT-DATE-R REDEFINES PAYR-SETTLEMENT-DATE.
               10  PAYR-YYYY  PIC 9(4).
               10  PAYR-MM    PIC 99.
               10  PAYR-DD    PIC 99.
           05  PAYR-FILLER          PIC X(20).
