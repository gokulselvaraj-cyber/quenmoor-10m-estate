      * ==================================================================
      * COPYBOOK : RATS014S - APAC STORAGE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATS014S.
           05  RATS-REC-TYPE        PIC X(2).
           05  RATS-RATE-NO               PIC X(12).
           05  RATS-STORAGE-REF           PIC X(16).
           05  RATS-BROKER-REF            PIC X(14).
           05  RATS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATS-CANCELLED-FLAG        PIC X.
           05  RATS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATS-INSURED-NAME          PIC X(60).
           05  RATS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATS-SURVEYOR-REF          PIC X(12).
           05  RATS-TREATY-REF            PIC X(12).
           05  RATS-QUANTITY              PIC S9(9) COMP.
           05  RATS-FILLER          PIC X(20).
