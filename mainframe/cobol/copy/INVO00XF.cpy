      * ==================================================================
      * COPYBOOK : INVO00XF - EMEA OFFSHORE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVO00XF.
           05  INVO-REC-TYPE        PIC X(2).
           05  INVO-INVOICE-NO            PIC X(12).
           05  INVO-OFFSHORE-REF          PIC X(10).
           05  INVO-SETTLEMENT-DATE       PIC 9(8).
           05  INVO-SETTLEMENT-DATE-R REDEFINES INVO-SETTLEMENT-DATE.
               10  INVO-YYYY  PIC 9(4).
               10  INVO-MM    PIC 99.
               10  INVO-DD    PIC 99.
           05  INVO-VOYAGE-REF            PIC X(16).
           05  INVO-EFFECTIVE-DATE        PIC 9(8).
           05  INVO-EFFECTIVE-DATE-R REDEFINES INVO-EFFECTIVE-DATE.
               10  INVO-YYYY  PIC 9(4).
               10  INVO-MM    PIC 99.
               10  INVO-DD    PIC 99.
           05  INVO-EXPIRY-DATE           PIC 9(8).
           05  INVO-EXPIRY-DATE-R REDEFINES INVO-EXPIRY-DATE.
               10  INVO-YYYY  PIC 9(4).
               10  INVO-MM    PIC 99.
               10  INVO-DD    PIC 99.
           05  INVO-VESSEL-NAME           PIC X(40).
           05  INVO-LIEN-FLAG             PIC X.
           05  INVO-LINE-COUNT            PIC S9(9) COMP.
           05  INVO-PRIORITY              PIC S9(9) COMP.
           05  INVO-FILLER          PIC X(19).
