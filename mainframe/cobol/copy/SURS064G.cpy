      * ==================================================================
      * COPYBOOK : SURS064G - AMER1STORAGE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURS064G.
           05  SURS-REC-TYPE        PIC X(2).
           05  SURS-SURVEYOR-NO           PIC X(12).
           05  SURS-STORAGE-REF           PIC X(10).
           05  SURS-UPDATED-TS            PIC X(26).
           05  SURS-CARGO-CLASS           PIC X(4).
           05  SURS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURS-SETTLEMENT-DATE       PIC 9(8).
           05  SURS-SETTLEMENT-DATE-R REDEFINES SURS-SETTLEMENT-DATE.
               10  SURS-YYYY  PIC 9(4).
               10  SURS-MM    PIC 99.
               10  SURS-DD    PIC 99.
           05  SURS-EFFECTIVE-DATE        PIC 9(8).
           05  SURS-EFFECTIVE-DATE-R REDEFINES SURS-EFFECTIVE-DATE.
               10  SURS-YYYY  PIC 9(4).
               10  SURS-MM    PIC 99.
               10  SURS-DD    PIC 99.
           05  SURS-CREATED-TS            PIC X(26).
           05  SURS-PRIORITY              PIC S9(9) COMP.
           05  SURS-PERIL-CODE            PIC X(4).
           05  SURS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURS-FILLER          PIC X(32).
