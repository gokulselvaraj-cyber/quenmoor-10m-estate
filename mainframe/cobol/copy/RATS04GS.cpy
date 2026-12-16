      * ==================================================================
      * COPYBOOK : RATS04GS - LEVANT STORAGE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATS04GS.
           05  RATS-REC-TYPE        PIC X(2).
           05  RATS-RATE-NO               PIC X(12).
           05  RATS-STORAGE-REF           PIC X(12).
           05  RATS-UPDATED-TS            PIC X(26).
           05  RATS-APPROVED-FLAG         PIC X.
           05  RATS-PRIORITY              PIC S9(9) COMP.
           05  RATS-EFFECTIVE-DATE        PIC 9(8).
           05  RATS-EFFECTIVE-DATE-R REDEFINES RATS-EFFECTIVE-DATE.
               10  RATS-YYYY  PIC 9(4).
               10  RATS-MM    PIC 99.
               10  RATS-DD    PIC 99.
           05  RATS-TREATY-REF            PIC X(12).
           05  RATS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATS-SETTLEMENT-DATE       PIC 9(8).
           05  RATS-SETTLEMENT-DATE-R REDEFINES RATS-SETTLEMENT-DATE.
               10  RATS-YYYY  PIC 9(4).
               10  RATS-MM    PIC 99.
               10  RATS-DD    PIC 99.
           05  RATS-LINE-COUNT            PIC S9(9) COMP.
           05  RATS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATS-STATUS-CODE           PIC X(3).
           05  RATS-REMARKS               PIC X(120).
           05  RATS-FILLER          PIC X(20).
