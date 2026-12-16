      * ==================================================================
      * COPYBOOK : INVS04HR - LEVANT STORAGE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVS04HR.
           05  INVS-REC-TYPE        PIC X(2).
           05  INVS-INVOICE-NO            PIC X(12).
           05  INVS-STORAGE-REF           PIC X(12).
           05  INVS-UPDATED-TS            PIC X(26).
           05  INVS-EFFECTIVE-DATE        PIC 9(8).
           05  INVS-EFFECTIVE-DATE-R REDEFINES INVS-EFFECTIVE-DATE.
               10  INVS-YYYY  PIC 9(4).
               10  INVS-MM    PIC 99.
               10  INVS-DD    PIC 99.
           05  INVS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVS-COUNTRY-CODE          PIC X(2).
           05  INVS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVS-CREATED-TS            PIC X(26).
           05  INVS-PERIL-CODE            PIC X(4).
           05  INVS-FILLER          PIC X(31).
