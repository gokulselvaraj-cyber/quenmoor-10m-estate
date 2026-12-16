      * ==================================================================
      * COPYBOOK : DOCO01N0 - APAC OFFSHORE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCO01N0.
           05  DOCO-REC-TYPE        PIC X(2).
           05  DOCO-DOCUMENT-NO           PIC X(12).
           05  DOCO-OFFSHORE-REF          PIC X(10).
           05  DOCO-VOYAGE-REF            PIC X(16).
           05  DOCO-SURVEYOR-REF          PIC X(12).
           05  DOCO-LIEN-FLAG             PIC X.
           05  DOCO-SETTLEMENT-DATE       PIC 9(8).
           05  DOCO-SETTLEMENT-DATE-R REDEFINES DOCO-SETTLEMENT-DATE.
               10  DOCO-YYYY  PIC 9(4).
               10  DOCO-MM    PIC 99.
               10  DOCO-DD    PIC 99.
           05  DOCO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCO-EXPIRY-DATE           PIC 9(8).
           05  DOCO-EXPIRY-DATE-R REDEFINES DOCO-EXPIRY-DATE.
               10  DOCO-YYYY  PIC 9(4).
               10  DOCO-MM    PIC 99.
               10  DOCO-DD    PIC 99.
           05  DOCO-PERIL-CODE            PIC X(4).
           05  DOCO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCO-PRIORITY              PIC S9(9) COMP.
           05  DOCO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCO-FILLER          PIC X(28).
