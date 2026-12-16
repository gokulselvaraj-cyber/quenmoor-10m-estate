      * ==================================================================
      * COPYBOOK : AUDR0798 - IBERIA1REINSURANCE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDR0798.
           05  AUDR-REC-TYPE        PIC X(2).
           05  AUDR-AUDIT-NO              PIC X(12).
           05  AUDR-REINSURANCE-REF       PIC X(16).
           05  AUDR-VOYAGE-REF            PIC X(16).
           05  AUDR-PORT-OF-LOADING       PIC X(5).
           05  AUDR-REMARKS               PIC X(120).
           05  AUDR-STATUS-CODE           PIC X(3).
           05  AUDR-SETTLEMENT-DATE       PIC 9(8).
           05  AUDR-SETTLEMENT-DATE-R REDEFINES AUDR-SETTLEMENT-DATE.
               10  AUDR-YYYY  PIC 9(4).
               10  AUDR-MM    PIC 99.
               10  AUDR-DD    PIC 99.
           05  AUDR-UPDATED-TS            PIC X(26).
           05  AUDR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDR-COUNTRY-CODE          PIC X(2).
           05  AUDR-CARGO-CLASS           PIC X(4).
           05  AUDR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDR-PERIL-CODE            PIC X(4).
           05  AUDR-FILLER          PIC X(36).
