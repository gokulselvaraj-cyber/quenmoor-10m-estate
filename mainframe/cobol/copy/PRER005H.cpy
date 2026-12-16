      * ==================================================================
      * COPYBOOK : PRER005H - REINSURANCE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRER005H.
           05  PRER-REC-TYPE        PIC X(2).
           05  PRER-PREMIUM-NO            PIC X(12).
           05  PRER-REINSURANCE-REF       PIC X(10).
           05  PRER-CONTACT-EMAIL         PIC X(80).
           05  PRER-EFFECTIVE-DATE        PIC 9(8).
           05  PRER-EFFECTIVE-DATE-R REDEFINES PRER-EFFECTIVE-DATE.
               10  PRER-YYYY  PIC 9(4).
               10  PRER-MM    PIC 99.
               10  PRER-DD    PIC 99.
           05  PRER-VOYAGE-REF            PIC X(16).
           05  PRER-BROKER-REF            PIC X(14).
           05  PRER-CREATED-BY            PIC X(12).
           05  PRER-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PRER-PERIL-CODE            PIC X(4).
           05  PRER-COUNTRY-CODE          PIC X(2).
           05  PRER-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PRER-CREATED-TS            PIC X(26).
           05  PRER-INSURED-NAME          PIC X(60).
           05  PRER-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PRER-FILLER          PIC X(21).
