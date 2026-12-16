      * ==================================================================
      * COPYBOOK : RATS01OS - AMER STORAGE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATS01OS.
           05  RATS-REC-TYPE        PIC X(2).
           05  RATS-RATE-NO               PIC X(12).
           05  RATS-STORAGE-REF           PIC X(16).
           05  RATS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATS-REMARKS               PIC X(120).
           05  RATS-VESSEL-NAME           PIC X(40).
           05  RATS-EFFECTIVE-DATE        PIC 9(8).
           05  RATS-EFFECTIVE-DATE-R REDEFINES RATS-EFFECTIVE-DATE.
               10  RATS-YYYY  PIC 9(4).
               10  RATS-MM    PIC 99.
               10  RATS-DD    PIC 99.
           05  RATS-QUANTITY              PIC S9(9) COMP.
           05  RATS-UPDATED-TS            PIC X(26).
           05  RATS-APPROVED-FLAG         PIC X.
           05  RATS-BROKER-REF            PIC X(14).
           05  RATS-FILLER          PIC X(20).
