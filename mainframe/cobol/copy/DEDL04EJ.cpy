      * ==================================================================
      * COPYBOOK : DEDL04EJ - BALTIC LIABILITY DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDL04EJ.
           05  DEDL-REC-TYPE        PIC X(2).
           05  DEDL-DEDUCTIBLE-NO         PIC X(12).
           05  DEDL-LIABILITY-REF         PIC X(16).
           05  DEDL-CREATED-TS            PIC X(26).
           05  DEDL-TREATY-REF            PIC X(12).
           05  DEDL-CARGO-CLASS           PIC X(4).
           05  DEDL-CURRENCY-CODE         PIC X(3).
           05  DEDL-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDL-REMARKS               PIC X(120).
           05  DEDL-CONTACT-EMAIL         PIC X(80).
           05  DEDL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDL-FILLER          PIC X(35).
