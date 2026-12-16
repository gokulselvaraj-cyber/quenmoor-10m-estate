      * ==================================================================
      * COPYBOOK : LEDO01LD - APAC OFFSHORE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDO01LD.
           05  LEDO-REC-TYPE        PIC X(2).
           05  LEDO-LEDGER-NO             PIC X(12).
           05  LEDO-OFFSHORE-REF          PIC X(16).
           05  LEDO-BROKER-REF            PIC X(14).
           05  LEDO-LIEN-FLAG             PIC X.
           05  LEDO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDO-INSURED-NAME          PIC X(60).
           05  LEDO-SETTLEMENT-DATE       PIC 9(8).
           05  LEDO-SETTLEMENT-DATE-R REDEFINES LEDO-SETTLEMENT-DATE.
               10  LEDO-YYYY  PIC 9(4).
               10  LEDO-MM    PIC 99.
               10  LEDO-DD    PIC 99.
           05  LEDO-CARGO-CLASS           PIC X(4).
           05  LEDO-VESSEL-NAME           PIC X(40).
           05  LEDO-PORT-OF-LOADING       PIC X(5).
           05  LEDO-REMARKS               PIC X(120).
           05  LEDO-UPDATED-TS            PIC X(26).
           05  LEDO-FILLER          PIC X(17).
