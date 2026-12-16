      * ==================================================================
      * COPYBOOK : CANH00WU - EMEA HULL CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANH00WU.
           05  CANH-REC-TYPE        PIC X(2).
           05  CANH-CANCELLATION-NO       PIC X(12).
           05  CANH-HULL-REF              PIC X(12).
           05  CANH-UPDATED-TS            PIC X(26).
           05  CANH-PERIL-CODE            PIC X(4).
           05  CANH-STATUS-CODE           PIC X(3).
           05  CANH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANH-COUNTRY-CODE          PIC X(2).
           05  CANH-INSURED-NAME          PIC X(60).
           05  CANH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANH-CARGO-CLASS           PIC X(4).
           05  CANH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANH-FILLER          PIC X(22).
