      * ==================================================================
      * COPYBOOK : JOUB070E - NORDIC1BROKER JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUB070E.
           05  JOUB-REC-TYPE        PIC X(2).
           05  JOUB-JOURNAL-NO            PIC X(12).
           05  JOUB-BROKER-REF            PIC X(10).
           05  JOUB-LIEN-FLAG             PIC X.
           05  JOUB-CARGO-CLASS           PIC X(4).
           05  JOUB-INSURED-NAME          PIC X(60).
           05  JOUB-PERIL-CODE            PIC X(4).
           05  JOUB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUB-SETTLEMENT-DATE       PIC 9(8).
           05  JOUB-SETTLEMENT-DATE-R REDEFINES JOUB-SETTLEMENT-DATE.
               10  JOUB-YYYY  PIC 9(4).
               10  JOUB-MM    PIC 99.
               10  JOUB-DD    PIC 99.
           05  JOUB-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUB-UPDATED-TS            PIC X(26).
           05  JOUB-CREATED-TS            PIC X(26).
           05  JOUB-FILLER          PIC X(30).
