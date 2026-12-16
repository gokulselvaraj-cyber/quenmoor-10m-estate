      * ==================================================================
      * COPYBOOK : COVP00II - PROJECT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVP00II.
           05  COVP-REC-TYPE        PIC X(2).
           05  COVP-COVERAGE-NO           PIC X(12).
           05  COVP-PROJECT-REF           PIC X(12).
           05  COVP-VOYAGE-REF            PIC X(16).
           05  COVP-PERIL-CODE            PIC X(4).
           05  COVP-SURVEYOR-REF          PIC X(12).
           05  COVP-UPDATED-TS            PIC X(26).
           05  COVP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVP-LIEN-FLAG             PIC X.
           05  COVP-STATUS-CODE           PIC X(3).
           05  COVP-PORT-OF-DISCHARGE     PIC X(5).
           05  COVP-CARGO-CLASS           PIC X(4).
           05  COVP-CANCELLED-FLAG        PIC X.
           05  COVP-COUNTRY-CODE          PIC X(2).
           05  COVP-FILLER          PIC X(34).
