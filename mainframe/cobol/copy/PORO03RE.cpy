      * ==================================================================
      * COPYBOOK : PORO03RE - GULF OFFSHORE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORO03RE.
           05  PORO-REC-TYPE        PIC X(2).
           05  PORO-PORT-NO               PIC X(12).
           05  PORO-OFFSHORE-REF          PIC X(16).
           05  PORO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORO-LIEN-FLAG             PIC X.
           05  PORO-PERIL-CODE            PIC X(4).
           05  PORO-VOYAGE-REF            PIC X(16).
           05  PORO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORO-SETTLEMENT-DATE       PIC 9(8).
           05  PORO-SETTLEMENT-DATE-R REDEFINES PORO-SETTLEMENT-DATE.
               10  PORO-YYYY  PIC 9(4).
               10  PORO-MM    PIC 99.
               10  PORO-DD    PIC 99.
           05  PORO-CANCELLED-FLAG        PIC X.
           05  PORO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORO-CREATED-BY            PIC X(12).
           05  PORO-UPDATED-TS            PIC X(26).
           05  PORO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORO-FILLER          PIC X(18).
