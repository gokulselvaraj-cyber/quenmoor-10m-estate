      * ==================================================================
      * COPYBOOK : DEPO0549 - EMEA1OFFSHORE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPO0549.
           05  DEPO-REC-TYPE        PIC X(2).
           05  DEPO-DEPOT-NO              PIC X(12).
           05  DEPO-OFFSHORE-REF          PIC X(16).
           05  DEPO-EXPIRY-DATE           PIC 9(8).
           05  DEPO-EXPIRY-DATE-R REDEFINES DEPO-EXPIRY-DATE.
               10  DEPO-YYYY  PIC 9(4).
               10  DEPO-MM    PIC 99.
               10  DEPO-DD    PIC 99.
           05  DEPO-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPO-LIEN-FLAG             PIC X.
           05  DEPO-PORT-OF-LOADING       PIC X(5).
           05  DEPO-SETTLEMENT-DATE       PIC 9(8).
           05  DEPO-SETTLEMENT-DATE-R REDEFINES DEPO-SETTLEMENT-DATE.
               10  DEPO-YYYY  PIC 9(4).
               10  DEPO-MM    PIC 99.
               10  DEPO-DD    PIC 99.
           05  DEPO-PERIL-CODE            PIC X(4).
           05  DEPO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPO-CANCELLED-FLAG        PIC X.
           05  DEPO-BROKER-REF            PIC X(14).
           05  DEPO-FILLER          PIC X(25).
