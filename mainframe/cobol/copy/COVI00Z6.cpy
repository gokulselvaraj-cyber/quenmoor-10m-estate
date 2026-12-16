      * ==================================================================
      * COPYBOOK : COVI00Z6 - EMEA INLAND COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVI00Z6.
           05  COVI-REC-TYPE        PIC X(2).
           05  COVI-COVERAGE-NO           PIC X(12).
           05  COVI-INLAND-REF            PIC X(10).
           05  COVI-COUNTRY-CODE          PIC X(2).
           05  COVI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVI-PORT-OF-DISCHARGE     PIC X(5).
           05  COVI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVI-SURVEYOR-REF          PIC X(12).
           05  COVI-TREATY-REF            PIC X(12).
           05  COVI-QUANTITY              PIC S9(9) COMP.
           05  COVI-FILLER          PIC X(34).
