      * ==================================================================
      * COPYBOOK : COVI04V6 - LEVANT INLAND COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVI04V6.
           05  COVI-REC-TYPE        PIC X(2).
           05  COVI-COVERAGE-NO           PIC X(12).
           05  COVI-INLAND-REF            PIC X(16).
           05  COVI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVI-CONTACT-EMAIL         PIC X(80).
           05  COVI-COUNTRY-CODE          PIC X(2).
           05  COVI-CREATED-BY            PIC X(12).
           05  COVI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVI-PRIORITY              PIC S9(9) COMP.
           05  COVI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVI-FILLER          PIC X(34).
