      * ==================================================================
      * COPYBOOK : PRER01TH - AMER REINSURANCE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRER01TH.
           05  PRER-REC-TYPE        PIC X(2).
           05  PRER-PREMIUM-NO            PIC X(12).
           05  PRER-REINSURANCE-REF       PIC X(12).
           05  PRER-QUANTITY              PIC S9(9) COMP.
           05  PRER-LIEN-FLAG             PIC X.
           05  PRER-CURRENCY-CODE         PIC X(3).
           05  PRER-EXPIRY-DATE           PIC 9(8).
           05  PRER-EXPIRY-DATE-R REDEFINES PRER-EXPIRY-DATE.
               10  PRER-YYYY  PIC 9(4).
               10  PRER-MM    PIC 99.
               10  PRER-DD    PIC 99.
           05  PRER-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PRER-VESSEL-NAME           PIC X(40).
           05  PRER-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PRER-UPDATED-TS            PIC X(26).
           05  PRER-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PRER-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PRER-CARGO-CLASS           PIC X(4).
           05  PRER-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PRER-FILLER          PIC X(21).
