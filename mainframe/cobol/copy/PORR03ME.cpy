      * ==================================================================
      * COPYBOOK : PORR03ME - GULF REINSURANCE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORR03ME.
           05  PORR-REC-TYPE        PIC X(2).
           05  PORR-PORT-NO               PIC X(12).
           05  PORR-REINSURANCE-REF       PIC X(16).
           05  PORR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORR-CURRENCY-CODE         PIC X(3).
           05  PORR-PORT-OF-DISCHARGE     PIC X(5).
           05  PORR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORR-REMARKS               PIC X(120).
           05  PORR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORR-VESSEL-NAME           PIC X(40).
           05  PORR-SETTLEMENT-DATE       PIC 9(8).
           05  PORR-SETTLEMENT-DATE-R REDEFINES PORR-SETTLEMENT-DATE.
               10  PORR-YYYY  PIC 9(4).
               10  PORR-MM    PIC 99.
               10  PORR-DD    PIC 99.
           05  PORR-LINE-COUNT            PIC S9(9) COMP.
           05  PORR-CARGO-CLASS           PIC X(4).
           05  PORR-FILLER          PIC X(30).
