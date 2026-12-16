      * ==================================================================
      * COPYBOOK : COVL00K6 - EMEA LIABILITY COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVL00K6.
           05  COVL-REC-TYPE        PIC X(2).
           05  COVL-COVERAGE-NO           PIC X(12).
           05  COVL-LIABILITY-REF         PIC X(10).
           05  COVL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVL-CONTACT-EMAIL         PIC X(80).
           05  COVL-APPROVED-FLAG         PIC X.
           05  COVL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVL-CREATED-TS            PIC X(26).
           05  COVL-VESSEL-NAME           PIC X(40).
           05  COVL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVL-LIEN-FLAG             PIC X.
           05  COVL-FILLER          PIC X(22).
