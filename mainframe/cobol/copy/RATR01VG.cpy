      * ==================================================================
      * COPYBOOK : RATR01VG - AMER REINSURANCE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATR01VG.
           05  RATR-REC-TYPE        PIC X(2).
           05  RATR-RATE-NO               PIC X(12).
           05  RATR-REINSURANCE-REF       PIC X(16).
           05  RATR-PORT-OF-LOADING       PIC X(5).
           05  RATR-CONTACT-EMAIL         PIC X(80).
           05  RATR-VESSEL-NAME           PIC X(40).
           05  RATR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATR-REMARKS               PIC X(120).
           05  RATR-EXPIRY-DATE           PIC 9(8).
           05  RATR-EXPIRY-DATE-R REDEFINES RATR-EXPIRY-DATE.
               10  RATR-YYYY  PIC 9(4).
               10  RATR-MM    PIC 99.
               10  RATR-DD    PIC 99.
           05  RATR-EFFECTIVE-DATE        PIC 9(8).
           05  RATR-EFFECTIVE-DATE-R REDEFINES RATR-EFFECTIVE-DATE.
               10  RATR-YYYY  PIC 9(4).
               10  RATR-MM    PIC 99.
               10  RATR-DD    PIC 99.
           05  RATR-BROKER-REF            PIC X(14).
           05  RATR-CREATED-BY            PIC X(12).
           05  RATR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATR-PERIL-CODE            PIC X(4).
           05  RATR-FILLER          PIC X(20).
