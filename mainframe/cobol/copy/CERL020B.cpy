      * ==================================================================
      * COPYBOOK : CERL020B - AMER LIABILITY CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERL020B.
           05  CERL-REC-TYPE        PIC X(2).
           05  CERL-CERTIFICATE-NO        PIC X(12).
           05  CERL-LIABILITY-REF         PIC X(10).
           05  CERL-PORT-OF-DISCHARGE     PIC X(5).
           05  CERL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERL-TREATY-REF            PIC X(12).
           05  CERL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERL-QUANTITY              PIC S9(9) COMP.
           05  CERL-BROKER-REF            PIC X(14).
           05  CERL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERL-LIEN-FLAG             PIC X.
           05  CERL-FILLER          PIC X(27).
