      * ==================================================================
      * COPYBOOK : CONS05AY - EMEA1STORAGE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS05AY.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONTAINER-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(10).
           05  CONS-BROKER-REF            PIC X(14).
           05  CONS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONS-VOYAGE-REF            PIC X(16).
           05  CONS-EXPIRY-DATE           PIC 9(8).
           05  CONS-EXPIRY-DATE-R REDEFINES CONS-EXPIRY-DATE.
               10  CONS-YYYY  PIC 9(4).
               10  CONS-MM    PIC 99.
               10  CONS-DD    PIC 99.
           05  CONS-INSURED-NAME          PIC X(60).
           05  CONS-UPDATED-TS            PIC X(26).
           05  CONS-CARGO-CLASS           PIC X(4).
           05  CONS-PERIL-CODE            PIC X(4).
           05  CONS-PORT-OF-LOADING       PIC X(5).
           05  CONS-VESSEL-NAME           PIC X(40).
           05  CONS-SURVEYOR-REF          PIC X(12).
           05  CONS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONS-FILLER          PIC X(26).
