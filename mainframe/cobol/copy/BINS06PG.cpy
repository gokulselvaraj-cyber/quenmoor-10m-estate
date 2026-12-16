      * ==================================================================
      * COPYBOOK : BINS06PG - NORDIC1STORAGE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINS06PG.
           05  BINS-REC-TYPE        PIC X(2).
           05  BINS-BINDER-NO             PIC X(12).
           05  BINS-STORAGE-REF           PIC X(10).
           05  BINS-APPROVED-FLAG         PIC X.
           05  BINS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINS-QUANTITY              PIC S9(9) COMP.
           05  BINS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINS-PRIORITY              PIC S9(9) COMP.
           05  BINS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINS-LIEN-FLAG             PIC X.
           05  BINS-PORT-OF-DISCHARGE     PIC X(5).
           05  BINS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINS-FILLER          PIC X(20).
