      * ==================================================================
      * COPYBOOK : CLAI05FU - EMEA1INLAND CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAI05FU.
           05  CLAI-REC-TYPE        PIC X(2).
           05  CLAI-CLAUSE-NO             PIC X(12).
           05  CLAI-INLAND-REF            PIC X(16).
           05  CLAI-SURVEYOR-REF          PIC X(12).
           05  CLAI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAI-LIEN-FLAG             PIC X.
           05  CLAI-PERIL-CODE            PIC X(4).
           05  CLAI-COUNTRY-CODE          PIC X(2).
           05  CLAI-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAI-BROKER-REF            PIC X(14).
           05  CLAI-CARGO-CLASS           PIC X(4).
           05  CLAI-FILLER          PIC X(34).
