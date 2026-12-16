      * ==================================================================
      * COPYBOOK : CERL05CB - EMEA1LIABILITY CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERL05CB.
           05  CERL-REC-TYPE        PIC X(2).
           05  CERL-CERTIFICATE-NO        PIC X(12).
           05  CERL-LIABILITY-REF         PIC X(10).
           05  CERL-VOYAGE-REF            PIC X(16).
           05  CERL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERL-EXPIRY-DATE           PIC 9(8).
           05  CERL-EXPIRY-DATE-R REDEFINES CERL-EXPIRY-DATE.
               10  CERL-YYYY  PIC 9(4).
               10  CERL-MM    PIC 99.
               10  CERL-DD    PIC 99.
           05  CERL-CREATED-TS            PIC X(26).
           05  CERL-CARGO-CLASS           PIC X(4).
           05  CERL-PERIL-CODE            PIC X(4).
           05  CERL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERL-FILLER          PIC X(27).
