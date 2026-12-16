      * ==================================================================
      * COPYBOOK : RATS028S - NORDIC STORAGE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATS028S.
           05  RATS-REC-TYPE        PIC X(2).
           05  RATS-RATE-NO               PIC X(12).
           05  RATS-STORAGE-REF           PIC X(12).
           05  RATS-REMARKS               PIC X(120).
           05  RATS-QUANTITY              PIC S9(9) COMP.
           05  RATS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATS-PERIL-CODE            PIC X(4).
           05  RATS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATS-BROKER-REF            PIC X(14).
           05  RATS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATS-LIEN-FLAG             PIC X.
           05  RATS-FILLER          PIC X(20).
