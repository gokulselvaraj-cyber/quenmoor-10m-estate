      * ==================================================================
      * COPYBOOK : CONM07FM - IBERIA1MARINE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM07FM.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONTAINER-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(10).
           05  CONM-REMARKS               PIC X(120).
           05  CONM-CANCELLED-FLAG        PIC X.
           05  CONM-STATUS-CODE           PIC X(3).
           05  CONM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONM-COUNTRY-CODE          PIC X(2).
           05  CONM-APPROVED-FLAG         PIC X.
           05  CONM-BROKER-REF            PIC X(14).
           05  CONM-FILLER          PIC X(26).
