      * ==================================================================
      * COPYBOOK : RATR06VG - NORDIC1REINSURANCE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATR06VG.
           05  RATR-REC-TYPE        PIC X(2).
           05  RATR-RATE-NO               PIC X(12).
           05  RATR-REINSURANCE-REF       PIC X(16).
           05  RATR-PERIL-CODE            PIC X(4).
           05  RATR-PRIORITY              PIC S9(9) COMP.
           05  RATR-CURRENCY-CODE         PIC X(3).
           05  RATR-CREATED-TS            PIC X(26).
           05  RATR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATR-CANCELLED-FLAG        PIC X.
           05  RATR-LIEN-FLAG             PIC X.
           05  RATR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATR-FILLER          PIC X(20).
