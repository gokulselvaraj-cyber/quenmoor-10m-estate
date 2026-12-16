      * ==================================================================
      * COPYBOOK : ALLS01FM - APAC STORAGE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLS01FM.
           05  ALLS-REC-TYPE        PIC X(2).
           05  ALLS-ALLOCATION-NO         PIC X(12).
           05  ALLS-STORAGE-REF           PIC X(10).
           05  ALLS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLS-TREATY-REF            PIC X(12).
           05  ALLS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLS-PERIL-CODE            PIC X(4).
           05  ALLS-UPDATED-TS            PIC X(26).
           05  ALLS-LIEN-FLAG             PIC X.
           05  ALLS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLS-PORT-OF-LOADING       PIC X(5).
           05  ALLS-APPROVED-FLAG         PIC X.
           05  ALLS-FILLER          PIC X(26).
