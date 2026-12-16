      * ==================================================================
      * COPYBOOK : BINS001G - STORAGE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINS001G.
           05  BINS-REC-TYPE        PIC X(2).
           05  BINS-BINDER-NO             PIC X(12).
           05  BINS-STORAGE-REF           PIC X(12).
           05  BINS-CANCELLED-FLAG        PIC X.
           05  BINS-PERIL-CODE            PIC X(4).
           05  BINS-LIEN-FLAG             PIC X.
           05  BINS-CONTACT-EMAIL         PIC X(80).
           05  BINS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINS-CARGO-CLASS           PIC X(4).
           05  BINS-LINE-COUNT            PIC S9(9) COMP.
           05  BINS-CREATED-TS            PIC X(26).
           05  BINS-PORT-OF-DISCHARGE     PIC X(5).
           05  BINS-VESSEL-NAME           PIC X(40).
           05  BINS-CURRENCY-CODE         PIC X(3).
           05  BINS-REMARKS               PIC X(120).
           05  BINS-FILLER          PIC X(20).
