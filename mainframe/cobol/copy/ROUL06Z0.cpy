      * ==================================================================
      * COPYBOOK : ROUL06Z0 - NORDIC1LIABILITY ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUL06Z0.
           05  ROUL-REC-TYPE        PIC X(2).
           05  ROUL-ROUTE-NO              PIC X(12).
           05  ROUL-LIABILITY-REF         PIC X(12).
           05  ROUL-CONTACT-EMAIL         PIC X(80).
           05  ROUL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUL-CREATED-TS            PIC X(26).
           05  ROUL-CANCELLED-FLAG        PIC X.
           05  ROUL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUL-SETTLEMENT-DATE       PIC 9(8).
           05  ROUL-SETTLEMENT-DATE-R REDEFINES ROUL-SETTLEMENT-DATE.
               10  ROUL-YYYY  PIC 9(4).
               10  ROUL-MM    PIC 99.
               10  ROUL-DD    PIC 99.
           05  ROUL-UPDATED-TS            PIC X(26).
           05  ROUL-SURVEYOR-REF          PIC X(12).
           05  ROUL-PORT-OF-LOADING       PIC X(5).
           05  ROUL-FILLER          PIC X(28).
