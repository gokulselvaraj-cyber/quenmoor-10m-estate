      * ==================================================================
      * COPYBOOK : CURS052F - EMEA1STORAGE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURS052F.
           05  CURS-REC-TYPE        PIC X(2).
           05  CURS-CURRENCY-NO           PIC X(12).
           05  CURS-STORAGE-REF           PIC X(12).
           05  CURS-PORT-OF-DISCHARGE     PIC X(5).
           05  CURS-CREATED-BY            PIC X(12).
           05  CURS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURS-QUANTITY              PIC S9(9) COMP.
           05  CURS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURS-COUNTRY-CODE          PIC X(2).
           05  CURS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURS-TREATY-REF            PIC X(12).
           05  CURS-FILLER          PIC X(31).
