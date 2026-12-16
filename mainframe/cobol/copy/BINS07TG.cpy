      * ==================================================================
      * COPYBOOK : BINS07TG - GULF1STORAGE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINS07TG.
           05  BINS-REC-TYPE        PIC X(2).
           05  BINS-BINDER-NO             PIC X(12).
           05  BINS-STORAGE-REF           PIC X(12).
           05  BINS-LINE-COUNT            PIC S9(9) COMP.
           05  BINS-REMARKS               PIC X(120).
           05  BINS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINS-CREATED-BY            PIC X(12).
           05  BINS-COUNTRY-CODE          PIC X(2).
           05  BINS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINS-PRIORITY              PIC S9(9) COMP.
           05  BINS-FILLER          PIC X(20).
