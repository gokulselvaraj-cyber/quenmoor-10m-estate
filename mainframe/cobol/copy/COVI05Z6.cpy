      * ==================================================================
      * COPYBOOK : COVI05Z6 - APAC1INLAND COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVI05Z6.
           05  COVI-REC-TYPE        PIC X(2).
           05  COVI-COVERAGE-NO           PIC X(12).
           05  COVI-INLAND-REF            PIC X(12).
           05  COVI-APPROVED-FLAG         PIC X.
           05  COVI-VOYAGE-REF            PIC X(16).
           05  COVI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVI-BROKER-REF            PIC X(14).
           05  COVI-PORT-OF-DISCHARGE     PIC X(5).
           05  COVI-TREATY-REF            PIC X(12).
           05  COVI-QUANTITY              PIC S9(9) COMP.
           05  COVI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVI-CURRENCY-CODE         PIC X(3).
           05  COVI-VESSEL-NAME           PIC X(40).
           05  COVI-UPDATED-TS            PIC X(26).
           05  COVI-CREATED-TS            PIC X(26).
           05  COVI-FILLER          PIC X(34).
