      * ==================================================================
      * COPYBOOK : RENP06P5 - NORDIC1PROJECT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENP06P5.
           05  RENP-REC-TYPE        PIC X(2).
           05  RENP-RENEWAL-NO            PIC X(12).
           05  RENP-PROJECT-REF           PIC X(10).
           05  RENP-PERIL-CODE            PIC X(4).
           05  RENP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENP-VESSEL-NAME           PIC X(40).
           05  RENP-PORT-OF-LOADING       PIC X(5).
           05  RENP-VOYAGE-REF            PIC X(16).
           05  RENP-CARGO-CLASS           PIC X(4).
           05  RENP-PORT-OF-DISCHARGE     PIC X(5).
           05  RENP-CREATED-TS            PIC X(26).
           05  RENP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENP-EXPIRY-DATE           PIC 9(8).
           05  RENP-EXPIRY-DATE-R REDEFINES RENP-EXPIRY-DATE.
               10  RENP-YYYY  PIC 9(4).
               10  RENP-MM    PIC 99.
               10  RENP-DD    PIC 99.
           05  RENP-FILLER          PIC X(33).
