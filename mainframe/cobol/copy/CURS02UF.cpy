      * ==================================================================
      * COPYBOOK : CURS02UF - IBERIA STORAGE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURS02UF.
           05  CURS-REC-TYPE        PIC X(2).
           05  CURS-CURRENCY-NO           PIC X(12).
           05  CURS-STORAGE-REF           PIC X(16).
           05  CURS-UPDATED-TS            PIC X(26).
           05  CURS-CREATED-BY            PIC X(12).
           05  CURS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURS-CREATED-TS            PIC X(26).
           05  CURS-PERIL-CODE            PIC X(4).
           05  CURS-PRIORITY              PIC S9(9) COMP.
           05  CURS-PORT-OF-DISCHARGE     PIC X(5).
           05  CURS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURS-QUANTITY              PIC S9(9) COMP.
           05  CURS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURS-FILLER          PIC X(31).
