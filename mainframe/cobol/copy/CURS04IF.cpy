      * ==================================================================
      * COPYBOOK : CURS04IF - LEVANT STORAGE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURS04IF.
           05  CURS-REC-TYPE        PIC X(2).
           05  CURS-CURRENCY-NO           PIC X(12).
           05  CURS-STORAGE-REF           PIC X(12).
           05  CURS-VESSEL-NAME           PIC X(40).
           05  CURS-STATUS-CODE           PIC X(3).
           05  CURS-PORT-OF-LOADING       PIC X(5).
           05  CURS-UPDATED-TS            PIC X(26).
           05  CURS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURS-PERIL-CODE            PIC X(4).
           05  CURS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURS-FILLER          PIC X(31).
