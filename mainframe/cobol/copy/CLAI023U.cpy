      * ==================================================================
      * COPYBOOK : CLAI023U - AMER INLAND CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAI023U.
           05  CLAI-REC-TYPE        PIC X(2).
           05  CLAI-CLAUSE-NO             PIC X(12).
           05  CLAI-INLAND-REF            PIC X(10).
           05  CLAI-COUNTRY-CODE          PIC X(2).
           05  CLAI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAI-CREATED-TS            PIC X(26).
           05  CLAI-UPDATED-TS            PIC X(26).
           05  CLAI-INSURED-NAME          PIC X(60).
           05  CLAI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAI-BROKER-REF            PIC X(14).
           05  CLAI-QUANTITY              PIC S9(9) COMP.
           05  CLAI-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAI-PORT-OF-LOADING       PIC X(5).
           05  CLAI-FILLER          PIC X(34).
