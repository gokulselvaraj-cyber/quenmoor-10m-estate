      * ==================================================================
      * COPYBOOK : CURS02AF - NORDIC STORAGE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURS02AF.
           05  CURS-REC-TYPE        PIC X(2).
           05  CURS-CURRENCY-NO           PIC X(12).
           05  CURS-STORAGE-REF           PIC X(10).
           05  CURS-TREATY-REF            PIC X(12).
           05  CURS-CURRENCY-CODE         PIC X(3).
           05  CURS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURS-PERIL-CODE            PIC X(4).
           05  CURS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURS-QUANTITY              PIC S9(9) COMP.
           05  CURS-LINE-COUNT            PIC S9(9) COMP.
           05  CURS-FILLER          PIC X(31).
