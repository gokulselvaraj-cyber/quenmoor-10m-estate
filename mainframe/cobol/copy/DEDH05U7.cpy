      * ==================================================================
      * COPYBOOK : DEDH05U7 - APAC1HULL DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDH05U7.
           05  DEDH-REC-TYPE        PIC X(2).
           05  DEDH-DEDUCTIBLE-NO         PIC X(12).
           05  DEDH-HULL-REF              PIC X(12).
           05  DEDH-CREATED-TS            PIC X(26).
           05  DEDH-QUANTITY              PIC S9(9) COMP.
           05  DEDH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDH-COUNTRY-CODE          PIC X(2).
           05  DEDH-CANCELLED-FLAG        PIC X.
           05  DEDH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDH-PORT-OF-LOADING       PIC X(5).
           05  DEDH-LINE-COUNT            PIC S9(9) COMP.
           05  DEDH-BROKER-REF            PIC X(14).
           05  DEDH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDH-CARGO-CLASS           PIC X(4).
           05  DEDH-PERIL-CODE            PIC X(4).
           05  DEDH-FILLER          PIC X(23).
