      * ==================================================================
      * COPYBOOK : BINS079G - IBERIA1STORAGE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINS079G.
           05  BINS-REC-TYPE        PIC X(2).
           05  BINS-BINDER-NO             PIC X(12).
           05  BINS-STORAGE-REF           PIC X(10).
           05  BINS-SETTLEMENT-DATE       PIC 9(8).
           05  BINS-SETTLEMENT-DATE-R REDEFINES BINS-SETTLEMENT-DATE.
               10  BINS-YYYY  PIC 9(4).
               10  BINS-MM    PIC 99.
               10  BINS-DD    PIC 99.
           05  BINS-REMARKS               PIC X(120).
           05  BINS-VOYAGE-REF            PIC X(16).
           05  BINS-CARGO-CLASS           PIC X(4).
           05  BINS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINS-BROKER-REF            PIC X(14).
           05  BINS-PERIL-CODE            PIC X(4).
           05  BINS-FILLER          PIC X(20).
