      * ==================================================================
      * COPYBOOK : RATS050S - EMEA1STORAGE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATS050S.
           05  RATS-REC-TYPE        PIC X(2).
           05  RATS-RATE-NO               PIC X(12).
           05  RATS-STORAGE-REF           PIC X(12).
           05  RATS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATS-UPDATED-TS            PIC X(26).
           05  RATS-SURVEYOR-REF          PIC X(12).
           05  RATS-CREATED-TS            PIC X(26).
           05  RATS-LINE-COUNT            PIC S9(9) COMP.
           05  RATS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATS-SETTLEMENT-DATE       PIC 9(8).
           05  RATS-SETTLEMENT-DATE-R REDEFINES RATS-SETTLEMENT-DATE.
               10  RATS-YYYY  PIC 9(4).
               10  RATS-MM    PIC 99.
               10  RATS-DD    PIC 99.
           05  RATS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATS-EFFECTIVE-DATE        PIC 9(8).
           05  RATS-EFFECTIVE-DATE-R REDEFINES RATS-EFFECTIVE-DATE.
               10  RATS-YYYY  PIC 9(4).
               10  RATS-MM    PIC 99.
               10  RATS-DD    PIC 99.
           05  RATS-STATUS-CODE           PIC X(3).
           05  RATS-FILLER          PIC X(20).
