      * ==================================================================
      * COPYBOOK : CERL02KB - NORDIC LIABILITY CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERL02KB.
           05  CERL-REC-TYPE        PIC X(2).
           05  CERL-CERTIFICATE-NO        PIC X(12).
           05  CERL-LIABILITY-REF         PIC X(10).
           05  CERL-EXPIRY-DATE           PIC 9(8).
           05  CERL-EXPIRY-DATE-R REDEFINES CERL-EXPIRY-DATE.
               10  CERL-YYYY  PIC 9(4).
               10  CERL-MM    PIC 99.
               10  CERL-DD    PIC 99.
           05  CERL-CARGO-CLASS           PIC X(4).
           05  CERL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERL-SETTLEMENT-DATE       PIC 9(8).
           05  CERL-SETTLEMENT-DATE-R REDEFINES CERL-SETTLEMENT-DATE.
               10  CERL-YYYY  PIC 9(4).
               10  CERL-MM    PIC 99.
               10  CERL-DD    PIC 99.
           05  CERL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERL-SURVEYOR-REF          PIC X(12).
           05  CERL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERL-UPDATED-TS            PIC X(26).
           05  CERL-VESSEL-NAME           PIC X(40).
           05  CERL-QUANTITY              PIC S9(9) COMP.
           05  CERL-CURRENCY-CODE         PIC X(3).
           05  CERL-TREATY-REF            PIC X(12).
           05  CERL-FILLER          PIC X(27).
