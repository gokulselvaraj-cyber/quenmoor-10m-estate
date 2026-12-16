      * ==================================================================
      * COPYBOOK : REST000J - TRANSIT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REST000J.
           05  REST-REC-TYPE        PIC X(2).
           05  REST-RESERVE-NO            PIC X(12).
           05  REST-TRANSIT-REF           PIC X(16).
           05  REST-COUNTRY-CODE          PIC X(2).
           05  REST-VOYAGE-REF            PIC X(16).
           05  REST-APPROVED-FLAG         PIC X.
           05  REST-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REST-PERIL-CODE            PIC X(4).
           05  REST-CREATED-TS            PIC X(26).
           05  REST-SETTLEMENT-DATE       PIC 9(8).
           05  REST-SETTLEMENT-DATE-R REDEFINES REST-SETTLEMENT-DATE.
               10  REST-YYYY  PIC 9(4).
               10  REST-MM    PIC 99.
               10  REST-DD    PIC 99.
           05  REST-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REST-SURVEYOR-REF          PIC X(12).
           05  REST-BROKER-REF            PIC X(14).
           05  REST-FILLER          PIC X(35).
