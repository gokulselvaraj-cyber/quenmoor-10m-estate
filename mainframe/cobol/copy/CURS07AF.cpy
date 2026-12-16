      * ==================================================================
      * COPYBOOK : CURS07AF - IBERIA1STORAGE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURS07AF.
           05  CURS-REC-TYPE        PIC X(2).
           05  CURS-CURRENCY-NO           PIC X(12).
           05  CURS-STORAGE-REF           PIC X(16).
           05  CURS-SURVEYOR-REF          PIC X(12).
           05  CURS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURS-APPROVED-FLAG         PIC X.
           05  CURS-PORT-OF-DISCHARGE     PIC X(5).
           05  CURS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURS-CANCELLED-FLAG        PIC X.
           05  CURS-PERIL-CODE            PIC X(4).
           05  CURS-FILLER          PIC X(31).
