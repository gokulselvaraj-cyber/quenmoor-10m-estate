      * ==================================================================
      * COPYBOOK : SURS05KG - APAC1STORAGE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURS05KG.
           05  SURS-REC-TYPE        PIC X(2).
           05  SURS-SURVEYOR-NO           PIC X(12).
           05  SURS-STORAGE-REF           PIC X(12).
           05  SURS-PORT-OF-DISCHARGE     PIC X(5).
           05  SURS-PORT-OF-LOADING       PIC X(5).
           05  SURS-SETTLEMENT-DATE       PIC 9(8).
           05  SURS-SETTLEMENT-DATE-R REDEFINES SURS-SETTLEMENT-DATE.
               10  SURS-YYYY  PIC 9(4).
               10  SURS-MM    PIC 99.
               10  SURS-DD    PIC 99.
           05  SURS-SURVEYOR-REF          PIC X(12).
           05  SURS-CREATED-BY            PIC X(12).
           05  SURS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURS-PERIL-CODE            PIC X(4).
           05  SURS-VOYAGE-REF            PIC X(16).
           05  SURS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURS-FILLER          PIC X(32).
