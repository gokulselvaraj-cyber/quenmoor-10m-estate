      * ==================================================================
      * COPYBOOK : LEDR048D - BALTIC REINSURANCE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDR048D.
           05  LEDR-REC-TYPE        PIC X(2).
           05  LEDR-LEDGER-NO             PIC X(12).
           05  LEDR-REINSURANCE-REF       PIC X(12).
           05  LEDR-SETTLEMENT-DATE       PIC 9(8).
           05  LEDR-SETTLEMENT-DATE-R REDEFINES LEDR-SETTLEMENT-DATE.
               10  LEDR-YYYY  PIC 9(4).
               10  LEDR-MM    PIC 99.
               10  LEDR-DD    PIC 99.
           05  LEDR-VOYAGE-REF            PIC X(16).
           05  LEDR-COUNTRY-CODE          PIC X(2).
           05  LEDR-PRIORITY              PIC S9(9) COMP.
           05  LEDR-VESSEL-NAME           PIC X(40).
           05  LEDR-CONTACT-EMAIL         PIC X(80).
           05  LEDR-QUANTITY              PIC S9(9) COMP.
           05  LEDR-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDR-EXPIRY-DATE           PIC 9(8).
           05  LEDR-EXPIRY-DATE-R REDEFINES LEDR-EXPIRY-DATE.
               10  LEDR-YYYY  PIC 9(4).
               10  LEDR-MM    PIC 99.
               10  LEDR-DD    PIC 99.
           05  LEDR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDR-CANCELLED-FLAG        PIC X.
           05  LEDR-FILLER          PIC X(29).
