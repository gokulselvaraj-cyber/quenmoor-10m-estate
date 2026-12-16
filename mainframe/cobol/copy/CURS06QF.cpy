      * ==================================================================
      * COPYBOOK : CURS06QF - NORDIC1STORAGE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURS06QF.
           05  CURS-REC-TYPE        PIC X(2).
           05  CURS-CURRENCY-NO           PIC X(12).
           05  CURS-STORAGE-REF           PIC X(10).
           05  CURS-CREATED-BY            PIC X(12).
           05  CURS-PRIORITY              PIC S9(9) COMP.
           05  CURS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURS-STATUS-CODE           PIC X(3).
           05  CURS-VESSEL-NAME           PIC X(40).
           05  CURS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURS-TREATY-REF            PIC X(12).
           05  CURS-BROKER-REF            PIC X(14).
           05  CURS-PORT-OF-DISCHARGE     PIC X(5).
           05  CURS-EXPIRY-DATE           PIC 9(8).
           05  CURS-EXPIRY-DATE-R REDEFINES CURS-EXPIRY-DATE.
               10  CURS-YYYY  PIC 9(4).
               10  CURS-MM    PIC 99.
               10  CURS-DD    PIC 99.
           05  CURS-FILLER          PIC X(31).
