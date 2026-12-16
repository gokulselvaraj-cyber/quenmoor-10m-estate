      * ==================================================================
      * COPYBOOK : CURS03YF - BALTIC STORAGE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURS03YF.
           05  CURS-REC-TYPE        PIC X(2).
           05  CURS-CURRENCY-NO           PIC X(12).
           05  CURS-STORAGE-REF           PIC X(16).
           05  CURS-SETTLEMENT-DATE       PIC 9(8).
           05  CURS-SETTLEMENT-DATE-R REDEFINES CURS-SETTLEMENT-DATE.
               10  CURS-YYYY  PIC 9(4).
               10  CURS-MM    PIC 99.
               10  CURS-DD    PIC 99.
           05  CURS-CURRENCY-CODE         PIC X(3).
           05  CURS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURS-LINE-COUNT            PIC S9(9) COMP.
           05  CURS-CARGO-CLASS           PIC X(4).
           05  CURS-STATUS-CODE           PIC X(3).
           05  CURS-APPROVED-FLAG         PIC X.
           05  CURS-VOYAGE-REF            PIC X(16).
           05  CURS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURS-INSURED-NAME          PIC X(60).
           05  CURS-FILLER          PIC X(31).
