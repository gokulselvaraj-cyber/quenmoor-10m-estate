      * ==================================================================
      * COPYBOOK : RETR079K - IBERIA1REINSURANCE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETR079K.
           05  RETR-REC-TYPE        PIC X(2).
           05  RETR-RETROCESSION-NO       PIC X(12).
           05  RETR-REINSURANCE-REF       PIC X(16).
           05  RETR-VOYAGE-REF            PIC X(16).
           05  RETR-VESSEL-NAME           PIC X(40).
           05  RETR-PORT-OF-DISCHARGE     PIC X(5).
           05  RETR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETR-SETTLEMENT-DATE       PIC 9(8).
           05  RETR-SETTLEMENT-DATE-R REDEFINES RETR-SETTLEMENT-DATE.
               10  RETR-YYYY  PIC 9(4).
               10  RETR-MM    PIC 99.
               10  RETR-DD    PIC 99.
           05  RETR-CURRENCY-CODE         PIC X(3).
           05  RETR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETR-COUNTRY-CODE          PIC X(2).
           05  RETR-QUANTITY              PIC S9(9) COMP.
           05  RETR-PERIL-CODE            PIC X(4).
           05  RETR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETR-FILLER          PIC X(24).
