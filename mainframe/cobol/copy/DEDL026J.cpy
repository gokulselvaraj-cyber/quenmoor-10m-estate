      * ==================================================================
      * COPYBOOK : DEDL026J - AMER LIABILITY DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDL026J.
           05  DEDL-REC-TYPE        PIC X(2).
           05  DEDL-DEDUCTIBLE-NO         PIC X(12).
           05  DEDL-LIABILITY-REF         PIC X(12).
           05  DEDL-PRIORITY              PIC S9(9) COMP.
           05  DEDL-PORT-OF-LOADING       PIC X(5).
           05  DEDL-CREATED-TS            PIC X(26).
           05  DEDL-VESSEL-NAME           PIC X(40).
           05  DEDL-TREATY-REF            PIC X(12).
           05  DEDL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDL-BROKER-REF            PIC X(14).
           05  DEDL-FILLER          PIC X(35).
