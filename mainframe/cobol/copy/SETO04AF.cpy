      * ==================================================================
      * COPYBOOK : SETO04AF - BALTIC OFFSHORE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETO04AF.
           05  SETO-REC-TYPE        PIC X(2).
           05  SETO-SETTLEMENT-NO         PIC X(12).
           05  SETO-OFFSHORE-REF          PIC X(16).
           05  SETO-INSURED-NAME          PIC X(60).
           05  SETO-CREATED-TS            PIC X(26).
           05  SETO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETO-SETTLEMENT-DATE       PIC 9(8).
           05  SETO-SETTLEMENT-DATE-R REDEFINES SETO-SETTLEMENT-DATE.
               10  SETO-YYYY  PIC 9(4).
               10  SETO-MM    PIC 99.
               10  SETO-DD    PIC 99.
           05  SETO-PORT-OF-LOADING       PIC X(5).
           05  SETO-VESSEL-NAME           PIC X(40).
           05  SETO-EXPIRY-DATE           PIC 9(8).
           05  SETO-EXPIRY-DATE-R REDEFINES SETO-EXPIRY-DATE.
               10  SETO-YYYY  PIC 9(4).
               10  SETO-MM    PIC 99.
               10  SETO-DD    PIC 99.
           05  SETO-CREATED-BY            PIC X(12).
           05  SETO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETO-FILLER          PIC X(31).
