      * ==================================================================
      * COPYBOOK : PAYH02N4 - NORDIC HULL PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYH02N4.
           05  PAYH-REC-TYPE        PIC X(2).
           05  PAYH-PAYMENT-NO            PIC X(12).
           05  PAYH-HULL-REF              PIC X(10).
           05  PAYH-LINE-COUNT            PIC S9(9) COMP.
           05  PAYH-PERIL-CODE            PIC X(4).
           05  PAYH-VESSEL-NAME           PIC X(40).
           05  PAYH-STATUS-CODE           PIC X(3).
           05  PAYH-REMARKS               PIC X(120).
           05  PAYH-CREATED-BY            PIC X(12).
           05  PAYH-EFFECTIVE-DATE        PIC 9(8).
           05  PAYH-EFFECTIVE-DATE-R REDEFINES PAYH-EFFECTIVE-DATE.
               10  PAYH-YYYY  PIC 9(4).
               10  PAYH-MM    PIC 99.
               10  PAYH-DD    PIC 99.
           05  PAYH-CURRENCY-CODE         PIC X(3).
           05  PAYH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYH-UPDATED-TS            PIC X(26).
           05  PAYH-FILLER          PIC X(32).
