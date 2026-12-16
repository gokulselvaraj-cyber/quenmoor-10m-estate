      * ==================================================================
      * COPYBOOK : RATS00KS - EMEA STORAGE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATS00KS.
           05  RATS-REC-TYPE        PIC X(2).
           05  RATS-RATE-NO               PIC X(12).
           05  RATS-STORAGE-REF           PIC X(16).
           05  RATS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATS-CREATED-TS            PIC X(26).
           05  RATS-COUNTRY-CODE          PIC X(2).
           05  RATS-TREATY-REF            PIC X(12).
           05  RATS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATS-CURRENCY-CODE         PIC X(3).
           05  RATS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATS-STATUS-CODE           PIC X(3).
           05  RATS-FILLER          PIC X(20).
