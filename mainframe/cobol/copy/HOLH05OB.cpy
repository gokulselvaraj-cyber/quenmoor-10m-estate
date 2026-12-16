      * ==================================================================
      * COPYBOOK : HOLH05OB - APAC1HULL HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLH05OB.
           05  HOLH-REC-TYPE        PIC X(2).
           05  HOLH-HOLD-NO               PIC X(12).
           05  HOLH-HULL-REF              PIC X(16).
           05  HOLH-LIEN-FLAG             PIC X.
           05  HOLH-SETTLEMENT-DATE       PIC 9(8).
           05  HOLH-SETTLEMENT-DATE-R REDEFINES HOLH-SETTLEMENT-DATE.
               10  HOLH-YYYY  PIC 9(4).
               10  HOLH-MM    PIC 99.
               10  HOLH-DD    PIC 99.
           05  HOLH-REMARKS               PIC X(120).
           05  HOLH-CARGO-CLASS           PIC X(4).
           05  HOLH-STATUS-CODE           PIC X(3).
           05  HOLH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLH-FILLER          PIC X(27).
