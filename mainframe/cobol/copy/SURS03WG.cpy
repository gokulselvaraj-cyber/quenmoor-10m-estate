      * ==================================================================
      * COPYBOOK : SURS03WG - BALTIC STORAGE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURS03WG.
           05  SURS-REC-TYPE        PIC X(2).
           05  SURS-SURVEYOR-NO           PIC X(12).
           05  SURS-STORAGE-REF           PIC X(16).
           05  SURS-CANCELLED-FLAG        PIC X.
           05  SURS-CURRENCY-CODE         PIC X(3).
           05  SURS-CREATED-TS            PIC X(26).
           05  SURS-QUANTITY              PIC S9(9) COMP.
           05  SURS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURS-SETTLEMENT-DATE       PIC 9(8).
           05  SURS-SETTLEMENT-DATE-R REDEFINES SURS-SETTLEMENT-DATE.
               10  SURS-YYYY  PIC 9(4).
               10  SURS-MM    PIC 99.
               10  SURS-DD    PIC 99.
           05  SURS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURS-CARGO-CLASS           PIC X(4).
           05  SURS-INSURED-NAME          PIC X(60).
           05  SURS-PORT-OF-LOADING       PIC X(5).
           05  SURS-VESSEL-NAME           PIC X(40).
           05  SURS-FILLER          PIC X(32).
