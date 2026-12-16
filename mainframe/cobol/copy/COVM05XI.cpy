      * ==================================================================
      * COPYBOOK : COVM05XI - APAC1MARINE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVM05XI.
           05  COVM-REC-TYPE        PIC X(2).
           05  COVM-COVERAGE-NO           PIC X(12).
           05  COVM-MARINE-REF            PIC X(12).
           05  COVM-VOYAGE-REF            PIC X(16).
           05  COVM-PERIL-CODE            PIC X(4).
           05  COVM-SURVEYOR-REF          PIC X(12).
           05  COVM-CARGO-CLASS           PIC X(4).
           05  COVM-LIEN-FLAG             PIC X.
           05  COVM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVM-BROKER-REF            PIC X(14).
           05  COVM-PORT-OF-LOADING       PIC X(5).
           05  COVM-STATUS-CODE           PIC X(3).
           05  COVM-CREATED-BY            PIC X(12).
           05  COVM-QUANTITY              PIC S9(9) COMP.
           05  COVM-FILLER          PIC X(22).
