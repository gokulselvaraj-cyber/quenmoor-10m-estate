      * ==================================================================
      * COPYBOOK : CURS07UF - GULF1STORAGE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURS07UF.
           05  CURS-REC-TYPE        PIC X(2).
           05  CURS-CURRENCY-NO           PIC X(12).
           05  CURS-STORAGE-REF           PIC X(12).
           05  CURS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURS-UPDATED-TS            PIC X(26).
           05  CURS-APPROVED-FLAG         PIC X.
           05  CURS-COUNTRY-CODE          PIC X(2).
           05  CURS-CANCELLED-FLAG        PIC X.
           05  CURS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURS-LIEN-FLAG             PIC X.
           05  CURS-PORT-OF-LOADING       PIC X(5).
           05  CURS-FILLER          PIC X(31).
