      * ==================================================================
      * COPYBOOK : CERL034B - IBERIA LIABILITY CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERL034B.
           05  CERL-REC-TYPE        PIC X(2).
           05  CERL-CERTIFICATE-NO        PIC X(12).
           05  CERL-LIABILITY-REF         PIC X(16).
           05  CERL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERL-PERIL-CODE            PIC X(4).
           05  CERL-APPROVED-FLAG         PIC X.
           05  CERL-CARGO-CLASS           PIC X(4).
           05  CERL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERL-TREATY-REF            PIC X(12).
           05  CERL-CONTACT-EMAIL         PIC X(80).
           05  CERL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERL-CREATED-BY            PIC X(12).
           05  CERL-VOYAGE-REF            PIC X(16).
           05  CERL-FILLER          PIC X(27).
