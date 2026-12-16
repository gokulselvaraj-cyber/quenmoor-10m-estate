      * ==================================================================
      * COPYBOOK : RATS03CS - GULF STORAGE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATS03CS.
           05  RATS-REC-TYPE        PIC X(2).
           05  RATS-RATE-NO               PIC X(12).
           05  RATS-STORAGE-REF           PIC X(10).
           05  RATS-CREATED-TS            PIC X(26).
           05  RATS-QUANTITY              PIC S9(9) COMP.
           05  RATS-INSURED-NAME          PIC X(60).
           05  RATS-PORT-OF-LOADING       PIC X(5).
           05  RATS-TREATY-REF            PIC X(12).
           05  RATS-LIEN-FLAG             PIC X.
           05  RATS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATS-FILLER          PIC X(20).
