      * ==================================================================
      * COPYBOOK : RATR03JG - GULF REINSURANCE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATR03JG.
           05  RATR-REC-TYPE        PIC X(2).
           05  RATR-RATE-NO               PIC X(12).
           05  RATR-REINSURANCE-REF       PIC X(12).
           05  RATR-LIEN-FLAG             PIC X.
           05  RATR-PRIORITY              PIC S9(9) COMP.
           05  RATR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATR-CONTACT-EMAIL         PIC X(80).
           05  RATR-VESSEL-NAME           PIC X(40).
           05  RATR-PORT-OF-DISCHARGE     PIC X(5).
           05  RATR-SETTLEMENT-DATE       PIC 9(8).
           05  RATR-SETTLEMENT-DATE-R REDEFINES RATR-SETTLEMENT-DATE.
               10  RATR-YYYY  PIC 9(4).
               10  RATR-MM    PIC 99.
               10  RATR-DD    PIC 99.
           05  RATR-EXPIRY-DATE           PIC 9(8).
           05  RATR-EXPIRY-DATE-R REDEFINES RATR-EXPIRY-DATE.
               10  RATR-YYYY  PIC 9(4).
               10  RATR-MM    PIC 99.
               10  RATR-DD    PIC 99.
           05  RATR-UPDATED-TS            PIC X(26).
           05  RATR-FILLER          PIC X(20).
