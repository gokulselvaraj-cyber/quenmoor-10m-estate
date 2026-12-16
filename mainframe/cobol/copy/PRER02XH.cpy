      * ==================================================================
      * COPYBOOK : PRER02XH - IBERIA REINSURANCE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRER02XH.
           05  PRER-REC-TYPE        PIC X(2).
           05  PRER-PREMIUM-NO            PIC X(12).
           05  PRER-REINSURANCE-REF       PIC X(12).
           05  PRER-QUANTITY              PIC S9(9) COMP.
           05  PRER-COUNTRY-CODE          PIC X(2).
           05  PRER-VOYAGE-REF            PIC X(16).
           05  PRER-LINE-COUNT            PIC S9(9) COMP.
           05  PRER-TREATY-REF            PIC X(12).
           05  PRER-PERIL-CODE            PIC X(4).
           05  PRER-SURVEYOR-REF          PIC X(12).
           05  PRER-CARGO-CLASS           PIC X(4).
           05  PRER-CREATED-TS            PIC X(26).
           05  PRER-SETTLEMENT-DATE       PIC 9(8).
           05  PRER-SETTLEMENT-DATE-R REDEFINES PRER-SETTLEMENT-DATE.
               10  PRER-YYYY  PIC 9(4).
               10  PRER-MM    PIC 99.
               10  PRER-DD    PIC 99.
           05  PRER-FILLER          PIC X(21).
