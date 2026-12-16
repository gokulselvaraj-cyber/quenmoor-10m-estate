      * ==================================================================
      * COPYBOOK : ROUS06BO - AMER1STORAGE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUS06BO.
           05  ROUS-REC-TYPE        PIC X(2).
           05  ROUS-ROUTE-NO              PIC X(12).
           05  ROUS-STORAGE-REF           PIC X(12).
           05  ROUS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUS-BROKER-REF            PIC X(14).
           05  ROUS-EXPIRY-DATE           PIC 9(8).
           05  ROUS-EXPIRY-DATE-R REDEFINES ROUS-EXPIRY-DATE.
               10  ROUS-YYYY  PIC 9(4).
               10  ROUS-MM    PIC 99.
               10  ROUS-DD    PIC 99.
           05  ROUS-TREATY-REF            PIC X(12).
           05  ROUS-SETTLEMENT-DATE       PIC 9(8).
           05  ROUS-SETTLEMENT-DATE-R REDEFINES ROUS-SETTLEMENT-DATE.
               10  ROUS-YYYY  PIC 9(4).
               10  ROUS-MM    PIC 99.
               10  ROUS-DD    PIC 99.
           05  ROUS-SURVEYOR-REF          PIC X(12).
           05  ROUS-CREATED-TS            PIC X(26).
           05  ROUS-LIEN-FLAG             PIC X.
           05  ROUS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUS-VESSEL-NAME           PIC X(40).
           05  ROUS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUS-UPDATED-TS            PIC X(26).
           05  ROUS-FILLER          PIC X(28).
