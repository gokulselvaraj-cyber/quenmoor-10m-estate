      * ==================================================================
      * COPYBOOK : RATR04NG - LEVANT REINSURANCE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATR04NG.
           05  RATR-REC-TYPE        PIC X(2).
           05  RATR-RATE-NO               PIC X(12).
           05  RATR-REINSURANCE-REF       PIC X(10).
           05  RATR-CREATED-BY            PIC X(12).
           05  RATR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATR-VESSEL-NAME           PIC X(40).
           05  RATR-QUANTITY              PIC S9(9) COMP.
           05  RATR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATR-BROKER-REF            PIC X(14).
           05  RATR-VOYAGE-REF            PIC X(16).
           05  RATR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATR-FILLER          PIC X(20).
