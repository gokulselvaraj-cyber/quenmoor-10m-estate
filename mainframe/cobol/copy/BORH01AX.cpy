      * ==================================================================
      * COPYBOOK : BORH01AX - APAC HULL BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORH01AX.
           05  BORH-REC-TYPE        PIC X(2).
           05  BORH-BORDEREAU-NO          PIC X(12).
           05  BORH-HULL-REF              PIC X(12).
           05  BORH-APPROVED-FLAG         PIC X.
           05  BORH-CURRENCY-CODE         PIC X(3).
           05  BORH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORH-CANCELLED-FLAG        PIC X.
           05  BORH-INSURED-NAME          PIC X(60).
           05  BORH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORH-FILLER          PIC X(25).
