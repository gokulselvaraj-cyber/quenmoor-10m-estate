      * ==================================================================
      * COPYBOOK : PERI03Q7 - GULF INLAND PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERI03Q7.
           05  PERI-REC-TYPE        PIC X(2).
           05  PERI-PERIL-NO              PIC X(12).
           05  PERI-INLAND-REF            PIC X(16).
           05  PERI-QUANTITY              PIC S9(9) COMP.
           05  PERI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERI-CURRENCY-CODE         PIC X(3).
           05  PERI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERI-BROKER-REF            PIC X(14).
           05  PERI-LIEN-FLAG             PIC X.
           05  PERI-UPDATED-TS            PIC X(26).
           05  PERI-SETTLEMENT-DATE       PIC 9(8).
           05  PERI-SETTLEMENT-DATE-R REDEFINES PERI-SETTLEMENT-DATE.
               10  PERI-YYYY  PIC 9(4).
               10  PERI-MM    PIC 99.
               10  PERI-DD    PIC 99.
           05  PERI-PERIL-CODE            PIC X(4).
           05  PERI-FILLER          PIC X(23).
