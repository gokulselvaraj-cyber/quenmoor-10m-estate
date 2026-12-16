      * ==================================================================
      * COPYBOOK : HOLH02CB - NORDIC HULL HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLH02CB.
           05  HOLH-REC-TYPE        PIC X(2).
           05  HOLH-HOLD-NO               PIC X(12).
           05  HOLH-HULL-REF              PIC X(10).
           05  HOLH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLH-CANCELLED-FLAG        PIC X.
           05  HOLH-CARGO-CLASS           PIC X(4).
           05  HOLH-TREATY-REF            PIC X(12).
           05  HOLH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLH-APPROVED-FLAG         PIC X.
           05  HOLH-CREATED-TS            PIC X(26).
           05  HOLH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLH-SURVEYOR-REF          PIC X(12).
           05  HOLH-FILLER          PIC X(27).
