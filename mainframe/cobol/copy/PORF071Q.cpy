      * ==================================================================
      * COPYBOOK : PORF071Q - NORDIC1FLEET PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORF071Q.
           05  PORF-REC-TYPE        PIC X(2).
           05  PORF-PORT-NO               PIC X(12).
           05  PORF-FLEET-REF             PIC X(12).
           05  PORF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORF-CREATED-TS            PIC X(26).
           05  PORF-PERIL-CODE            PIC X(4).
           05  PORF-UPDATED-TS            PIC X(26).
           05  PORF-APPROVED-FLAG         PIC X.
           05  PORF-EXPIRY-DATE           PIC 9(8).
           05  PORF-EXPIRY-DATE-R REDEFINES PORF-EXPIRY-DATE.
               10  PORF-YYYY  PIC 9(4).
               10  PORF-MM    PIC 99.
               10  PORF-DD    PIC 99.
           05  PORF-CONTACT-EMAIL         PIC X(80).
           05  PORF-SURVEYOR-REF          PIC X(12).
           05  PORF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORF-FILLER          PIC X(30).
