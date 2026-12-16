      * ==================================================================
      * COPYBOOK : COVI07N6 - IBERIA1INLAND COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVI07N6.
           05  COVI-REC-TYPE        PIC X(2).
           05  COVI-COVERAGE-NO           PIC X(12).
           05  COVI-INLAND-REF            PIC X(10).
           05  COVI-PRIORITY              PIC S9(9) COMP.
           05  COVI-TREATY-REF            PIC X(12).
           05  COVI-QUANTITY              PIC S9(9) COMP.
           05  COVI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVI-CURRENCY-CODE         PIC X(3).
           05  COVI-CARGO-CLASS           PIC X(4).
           05  COVI-CREATED-BY            PIC X(12).
           05  COVI-CONTACT-EMAIL         PIC X(80).
           05  COVI-FILLER          PIC X(34).
