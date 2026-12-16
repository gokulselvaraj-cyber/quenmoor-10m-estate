      * ==================================================================
      * COPYBOOK : BINS03XG - BALTIC STORAGE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINS03XG.
           05  BINS-REC-TYPE        PIC X(2).
           05  BINS-BINDER-NO             PIC X(12).
           05  BINS-STORAGE-REF           PIC X(10).
           05  BINS-PERIL-CODE            PIC X(4).
           05  BINS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINS-INSURED-NAME          PIC X(60).
           05  BINS-REMARKS               PIC X(120).
           05  BINS-UPDATED-TS            PIC X(26).
           05  BINS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINS-SURVEYOR-REF          PIC X(12).
           05  BINS-VOYAGE-REF            PIC X(16).
           05  BINS-STATUS-CODE           PIC X(3).
           05  BINS-CREATED-TS            PIC X(26).
           05  BINS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINS-FILLER          PIC X(20).
