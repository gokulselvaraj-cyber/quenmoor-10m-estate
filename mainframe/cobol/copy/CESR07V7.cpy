      * ==================================================================
      * COPYBOOK : CESR07V7 - GULF1REINSURANCE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESR07V7.
           05  CESR-REC-TYPE        PIC X(2).
           05  CESR-CESSION-NO            PIC X(12).
           05  CESR-REINSURANCE-REF       PIC X(16).
           05  CESR-CREATED-BY            PIC X(12).
           05  CESR-CREATED-TS            PIC X(26).
           05  CESR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESR-PERIL-CODE            PIC X(4).
           05  CESR-QUANTITY              PIC S9(9) COMP.
           05  CESR-CARGO-CLASS           PIC X(4).
           05  CESR-LIEN-FLAG             PIC X.
           05  CESR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESR-TREATY-REF            PIC X(12).
           05  CESR-SETTLEMENT-DATE       PIC 9(8).
           05  CESR-SETTLEMENT-DATE-R REDEFINES CESR-SETTLEMENT-DATE.
               10  CESR-YYYY  PIC 9(4).
               10  CESR-MM    PIC 99.
               10  CESR-DD    PIC 99.
           05  CESR-FILLER          PIC X(35).
