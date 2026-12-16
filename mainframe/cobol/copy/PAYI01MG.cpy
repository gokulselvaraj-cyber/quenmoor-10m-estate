      * ==================================================================
      * COPYBOOK : PAYI01MG - APAC INLAND PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYI01MG.
           05  PAYI-REC-TYPE        PIC X(2).
           05  PAYI-PAYMENT-NO            PIC X(12).
           05  PAYI-INLAND-REF            PIC X(16).
           05  PAYI-PRIORITY              PIC S9(9) COMP.
           05  PAYI-PORT-OF-LOADING       PIC X(5).
           05  PAYI-SETTLEMENT-DATE       PIC 9(8).
           05  PAYI-SETTLEMENT-DATE-R REDEFINES PAYI-SETTLEMENT-DATE.
               10  PAYI-YYYY  PIC 9(4).
               10  PAYI-MM    PIC 99.
               10  PAYI-DD    PIC 99.
           05  PAYI-PERIL-CODE            PIC X(4).
           05  PAYI-BROKER-REF            PIC X(14).
           05  PAYI-CANCELLED-FLAG        PIC X.
           05  PAYI-UPDATED-TS            PIC X(26).
           05  PAYI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYI-FILLER          PIC X(32).
