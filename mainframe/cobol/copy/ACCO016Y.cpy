      * ==================================================================
      * COPYBOOK : ACCO016Y - APAC OFFSHORE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCO016Y.
           05  ACCO-REC-TYPE        PIC X(2).
           05  ACCO-ACCUMULATION-NO       PIC X(12).
           05  ACCO-OFFSHORE-REF          PIC X(12).
           05  ACCO-COUNTRY-CODE          PIC X(2).
           05  ACCO-CANCELLED-FLAG        PIC X.
           05  ACCO-REMARKS               PIC X(120).
           05  ACCO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCO-TREATY-REF            PIC X(12).
           05  ACCO-PRIORITY              PIC S9(9) COMP.
           05  ACCO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCO-APPROVED-FLAG         PIC X.
           05  ACCO-FILLER          PIC X(26).
