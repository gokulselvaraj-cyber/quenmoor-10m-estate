      * ==================================================================
      * COPYBOOK : EXCS04MD - LEVANT STORAGE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS04MD.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCLUSION-NO          PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(16).
           05  EXCS-CREATED-TS            PIC X(26).
           05  EXCS-PRIORITY              PIC S9(9) COMP.
           05  EXCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCS-CANCELLED-FLAG        PIC X.
           05  EXCS-PERIL-CODE            PIC X(4).
           05  EXCS-SETTLEMENT-DATE       PIC 9(8).
           05  EXCS-SETTLEMENT-DATE-R REDEFINES EXCS-SETTLEMENT-DATE.
               10  EXCS-YYYY  PIC 9(4).
               10  EXCS-MM    PIC 99.
               10  EXCS-DD    PIC 99.
           05  EXCS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCS-APPROVED-FLAG         PIC X.
           05  EXCS-BROKER-REF            PIC X(14).
           05  EXCS-CARGO-CLASS           PIC X(4).
           05  EXCS-FILLER          PIC X(29).
