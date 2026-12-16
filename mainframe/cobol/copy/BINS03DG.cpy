      * ==================================================================
      * COPYBOOK : BINS03DG - GULF STORAGE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINS03DG.
           05  BINS-REC-TYPE        PIC X(2).
           05  BINS-BINDER-NO             PIC X(12).
           05  BINS-STORAGE-REF           PIC X(10).
           05  BINS-UPDATED-TS            PIC X(26).
           05  BINS-QUANTITY              PIC S9(9) COMP.
           05  BINS-LIEN-FLAG             PIC X.
           05  BINS-CARGO-CLASS           PIC X(4).
           05  BINS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINS-STATUS-CODE           PIC X(3).
           05  BINS-APPROVED-FLAG         PIC X.
           05  BINS-PERIL-CODE            PIC X(4).
           05  BINS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINS-COUNTRY-CODE          PIC X(2).
           05  BINS-CANCELLED-FLAG        PIC X.
           05  BINS-FILLER          PIC X(20).
