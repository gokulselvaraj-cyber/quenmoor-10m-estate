      * ==================================================================
      * COPYBOOK : QUOR0462 - BALTIC REINSURANCE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOR0462.
           05  QUOR-REC-TYPE        PIC X(2).
           05  QUOR-QUOTE-NO              PIC X(12).
           05  QUOR-REINSURANCE-REF       PIC X(16).
           05  QUOR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOR-INSURED-NAME          PIC X(60).
           05  QUOR-VOYAGE-REF            PIC X(16).
           05  QUOR-VESSEL-NAME           PIC X(40).
           05  QUOR-COUNTRY-CODE          PIC X(2).
           05  QUOR-CREATED-BY            PIC X(12).
           05  QUOR-LINE-COUNT            PIC S9(9) COMP.
           05  QUOR-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOR-SETTLEMENT-DATE       PIC 9(8).
           05  QUOR-SETTLEMENT-DATE-R REDEFINES QUOR-SETTLEMENT-DATE.
               10  QUOR-YYYY  PIC 9(4).
               10  QUOR-MM    PIC 99.
               10  QUOR-DD    PIC 99.
           05  QUOR-CONTACT-EMAIL         PIC X(80).
           05  QUOR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOR-APPROVED-FLAG         PIC X.
           05  QUOR-FILLER          PIC X(18).
