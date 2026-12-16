      * ==================================================================
      * COPYBOOK : HOLH06SB - NORDIC1HULL HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLH06SB.
           05  HOLH-REC-TYPE        PIC X(2).
           05  HOLH-HOLD-NO               PIC X(12).
           05  HOLH-HULL-REF              PIC X(16).
           05  HOLH-REMARKS               PIC X(120).
           05  HOLH-COUNTRY-CODE          PIC X(2).
           05  HOLH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLH-LINE-COUNT            PIC S9(9) COMP.
           05  HOLH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLH-INSURED-NAME          PIC X(60).
           05  HOLH-QUANTITY              PIC S9(9) COMP.
           05  HOLH-CARGO-CLASS           PIC X(4).
           05  HOLH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLH-FILLER          PIC X(27).
