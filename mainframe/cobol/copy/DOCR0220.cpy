      * ==================================================================
      * COPYBOOK : DOCR0220 - AMER REINSURANCE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCR0220.
           05  DOCR-REC-TYPE        PIC X(2).
           05  DOCR-DOCUMENT-NO           PIC X(12).
           05  DOCR-REINSURANCE-REF       PIC X(10).
           05  DOCR-UPDATED-TS            PIC X(26).
           05  DOCR-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCR-SETTLEMENT-DATE       PIC 9(8).
           05  DOCR-SETTLEMENT-DATE-R REDEFINES DOCR-SETTLEMENT-DATE.
               10  DOCR-YYYY  PIC 9(4).
               10  DOCR-MM    PIC 99.
               10  DOCR-DD    PIC 99.
           05  DOCR-LINE-COUNT            PIC S9(9) COMP.
           05  DOCR-BROKER-REF            PIC X(14).
           05  DOCR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCR-VOYAGE-REF            PIC X(16).
           05  DOCR-CONTACT-EMAIL         PIC X(80).
           05  DOCR-CURRENCY-CODE         PIC X(3).
           05  DOCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCR-FILLER          PIC X(16).
