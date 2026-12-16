      * ==================================================================
      * COPYBOOK : CURS01QF - AMER STORAGE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURS01QF.
           05  CURS-REC-TYPE        PIC X(2).
           05  CURS-CURRENCY-NO           PIC X(12).
           05  CURS-STORAGE-REF           PIC X(16).
           05  CURS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURS-COUNTRY-CODE          PIC X(2).
           05  CURS-BROKER-REF            PIC X(14).
           05  CURS-CREATED-BY            PIC X(12).
           05  CURS-CURRENCY-CODE         PIC X(3).
           05  CURS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURS-CREATED-TS            PIC X(26).
           05  CURS-STATUS-CODE           PIC X(3).
           05  CURS-PRIORITY              PIC S9(9) COMP.
           05  CURS-LIEN-FLAG             PIC X.
           05  CURS-PERIL-CODE            PIC X(4).
           05  CURS-SETTLEMENT-DATE       PIC 9(8).
           05  CURS-SETTLEMENT-DATE-R REDEFINES CURS-SETTLEMENT-DATE.
               10  CURS-YYYY  PIC 9(4).
               10  CURS-MM    PIC 99.
               10  CURS-DD    PIC 99.
           05  CURS-FILLER          PIC X(31).
