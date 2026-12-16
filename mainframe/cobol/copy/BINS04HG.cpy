      * ==================================================================
      * COPYBOOK : BINS04HG - LEVANT STORAGE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINS04HG.
           05  BINS-REC-TYPE        PIC X(2).
           05  BINS-BINDER-NO             PIC X(12).
           05  BINS-STORAGE-REF           PIC X(10).
           05  BINS-PORT-OF-LOADING       PIC X(5).
           05  BINS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINS-COUNTRY-CODE          PIC X(2).
           05  BINS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINS-PERIL-CODE            PIC X(4).
           05  BINS-SURVEYOR-REF          PIC X(12).
           05  BINS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINS-FILLER          PIC X(20).
