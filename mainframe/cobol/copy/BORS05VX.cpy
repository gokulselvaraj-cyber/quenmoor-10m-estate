      * ==================================================================
      * COPYBOOK : BORS05VX - APAC1STORAGE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORS05VX.
           05  BORS-REC-TYPE        PIC X(2).
           05  BORS-BORDEREAU-NO          PIC X(12).
           05  BORS-STORAGE-REF           PIC X(10).
           05  BORS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORS-EXPIRY-DATE           PIC 9(8).
           05  BORS-EXPIRY-DATE-R REDEFINES BORS-EXPIRY-DATE.
               10  BORS-YYYY  PIC 9(4).
               10  BORS-MM    PIC 99.
               10  BORS-DD    PIC 99.
           05  BORS-VESSEL-NAME           PIC X(40).
           05  BORS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORS-UPDATED-TS            PIC X(26).
           05  BORS-CREATED-BY            PIC X(12).
           05  BORS-REMARKS               PIC X(120).
           05  BORS-FILLER          PIC X(37).
