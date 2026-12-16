      * ==================================================================
      * COPYBOOK : PERR07UJ - GULF1REINSURANCE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERR07UJ.
           05  PERR-REC-TYPE        PIC X(2).
           05  PERR-PERIL-NO              PIC X(12).
           05  PERR-REINSURANCE-REF       PIC X(12).
           05  PERR-UPDATED-TS            PIC X(26).
           05  PERR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERR-CREATED-BY            PIC X(12).
           05  PERR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERR-EXPIRY-DATE           PIC 9(8).
           05  PERR-EXPIRY-DATE-R REDEFINES PERR-EXPIRY-DATE.
               10  PERR-YYYY  PIC 9(4).
               10  PERR-MM    PIC 99.
               10  PERR-DD    PIC 99.
           05  PERR-LIEN-FLAG             PIC X.
           05  PERR-SETTLEMENT-DATE       PIC 9(8).
           05  PERR-SETTLEMENT-DATE-R REDEFINES PERR-SETTLEMENT-DATE.
               10  PERR-YYYY  PIC 9(4).
               10  PERR-MM    PIC 99.
               10  PERR-DD    PIC 99.
           05  PERR-FILLER          PIC X(35).
