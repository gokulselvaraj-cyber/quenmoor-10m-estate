      * ==================================================================
      * COPYBOOK : INCO025P - AMER OFFSHORE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCO025P.
           05  INCO-REC-TYPE        PIC X(2).
           05  INCO-INCIDENT-NO           PIC X(12).
           05  INCO-OFFSHORE-REF          PIC X(12).
           05  INCO-APPROVED-FLAG         PIC X.
           05  INCO-PRIORITY              PIC S9(9) COMP.
           05  INCO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCO-COUNTRY-CODE          PIC X(2).
           05  INCO-TREATY-REF            PIC X(12).
           05  INCO-EFFECTIVE-DATE        PIC 9(8).
           05  INCO-EFFECTIVE-DATE-R REDEFINES INCO-EFFECTIVE-DATE.
               10  INCO-YYYY  PIC 9(4).
               10  INCO-MM    PIC 99.
               10  INCO-DD    PIC 99.
           05  INCO-EXPIRY-DATE           PIC 9(8).
           05  INCO-EXPIRY-DATE-R REDEFINES INCO-EXPIRY-DATE.
               10  INCO-YYYY  PIC 9(4).
               10  INCO-MM    PIC 99.
               10  INCO-DD    PIC 99.
           05  INCO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCO-UPDATED-TS            PIC X(26).
           05  INCO-CARGO-CLASS           PIC X(4).
           05  INCO-FILLER          PIC X(29).
