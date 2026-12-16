      * ==================================================================
      * COPYBOOK : RATS06OS - NORDIC1STORAGE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATS06OS.
           05  RATS-REC-TYPE        PIC X(2).
           05  RATS-RATE-NO               PIC X(12).
           05  RATS-STORAGE-REF           PIC X(10).
           05  RATS-APPROVED-FLAG         PIC X.
           05  RATS-COUNTRY-CODE          PIC X(2).
           05  RATS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATS-CREATED-BY            PIC X(12).
           05  RATS-SETTLEMENT-DATE       PIC 9(8).
           05  RATS-SETTLEMENT-DATE-R REDEFINES RATS-SETTLEMENT-DATE.
               10  RATS-YYYY  PIC 9(4).
               10  RATS-MM    PIC 99.
               10  RATS-DD    PIC 99.
           05  RATS-SURVEYOR-REF          PIC X(12).
           05  RATS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATS-LINE-COUNT            PIC S9(9) COMP.
           05  RATS-PERIL-CODE            PIC X(4).
           05  RATS-CREATED-TS            PIC X(26).
           05  RATS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATS-FILLER          PIC X(20).
