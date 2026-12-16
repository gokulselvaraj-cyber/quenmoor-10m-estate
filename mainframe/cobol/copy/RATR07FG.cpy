      * ==================================================================
      * COPYBOOK : RATR07FG - IBERIA1REINSURANCE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATR07FG.
           05  RATR-REC-TYPE        PIC X(2).
           05  RATR-RATE-NO               PIC X(12).
           05  RATR-REINSURANCE-REF       PIC X(16).
           05  RATR-EXPIRY-DATE           PIC 9(8).
           05  RATR-EXPIRY-DATE-R REDEFINES RATR-EXPIRY-DATE.
               10  RATR-YYYY  PIC 9(4).
               10  RATR-MM    PIC 99.
               10  RATR-DD    PIC 99.
           05  RATR-INSURED-NAME          PIC X(60).
           05  RATR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATR-LIEN-FLAG             PIC X.
           05  RATR-BROKER-REF            PIC X(14).
           05  RATR-REMARKS               PIC X(120).
           05  RATR-CONTACT-EMAIL         PIC X(80).
           05  RATR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATR-PORT-OF-DISCHARGE     PIC X(5).
           05  RATR-FILLER          PIC X(20).
