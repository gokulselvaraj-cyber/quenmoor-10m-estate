      * ==================================================================
      * COPYBOOK : INVO071F - NORDIC1OFFSHORE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVO071F.
           05  INVO-REC-TYPE        PIC X(2).
           05  INVO-INVOICE-NO            PIC X(12).
           05  INVO-OFFSHORE-REF          PIC X(12).
           05  INVO-EFFECTIVE-DATE        PIC 9(8).
           05  INVO-EFFECTIVE-DATE-R REDEFINES INVO-EFFECTIVE-DATE.
               10  INVO-YYYY  PIC 9(4).
               10  INVO-MM    PIC 99.
               10  INVO-DD    PIC 99.
           05  INVO-VESSEL-NAME           PIC X(40).
           05  INVO-LIEN-FLAG             PIC X.
           05  INVO-PORT-OF-LOADING       PIC X(5).
           05  INVO-CURRENCY-CODE         PIC X(3).
           05  INVO-PERIL-CODE            PIC X(4).
           05  INVO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVO-FILLER          PIC X(19).
