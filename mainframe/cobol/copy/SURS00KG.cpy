      * ==================================================================
      * COPYBOOK : SURS00KG - EMEA STORAGE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURS00KG.
           05  SURS-REC-TYPE        PIC X(2).
           05  SURS-SURVEYOR-NO           PIC X(12).
           05  SURS-STORAGE-REF           PIC X(10).
           05  SURS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURS-APPROVED-FLAG         PIC X.
           05  SURS-CANCELLED-FLAG        PIC X.
           05  SURS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURS-CURRENCY-CODE         PIC X(3).
           05  SURS-PORT-OF-DISCHARGE     PIC X(5).
           05  SURS-PERIL-CODE            PIC X(4).
           05  SURS-STATUS-CODE           PIC X(3).
           05  SURS-EFFECTIVE-DATE        PIC 9(8).
           05  SURS-EFFECTIVE-DATE-R REDEFINES SURS-EFFECTIVE-DATE.
               10  SURS-YYYY  PIC 9(4).
               10  SURS-MM    PIC 99.
               10  SURS-DD    PIC 99.
           05  SURS-FILLER          PIC X(32).
