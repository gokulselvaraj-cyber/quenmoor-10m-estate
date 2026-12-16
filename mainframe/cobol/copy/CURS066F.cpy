      * ==================================================================
      * COPYBOOK : CURS066F - AMER1STORAGE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURS066F.
           05  CURS-REC-TYPE        PIC X(2).
           05  CURS-CURRENCY-NO           PIC X(12).
           05  CURS-STORAGE-REF           PIC X(10).
           05  CURS-STATUS-CODE           PIC X(3).
           05  CURS-EFFECTIVE-DATE        PIC 9(8).
           05  CURS-EFFECTIVE-DATE-R REDEFINES CURS-EFFECTIVE-DATE.
               10  CURS-YYYY  PIC 9(4).
               10  CURS-MM    PIC 99.
               10  CURS-DD    PIC 99.
           05  CURS-CURRENCY-CODE         PIC X(3).
           05  CURS-CONTACT-EMAIL         PIC X(80).
           05  CURS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURS-VOYAGE-REF            PIC X(16).
           05  CURS-PORT-OF-DISCHARGE     PIC X(5).
           05  CURS-CANCELLED-FLAG        PIC X.
           05  CURS-FILLER          PIC X(31).
