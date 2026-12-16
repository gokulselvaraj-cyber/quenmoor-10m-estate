      * ==================================================================
      * COPYBOOK : ALLH00QM - EMEA HULL ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLH00QM.
           05  ALLH-REC-TYPE        PIC X(2).
           05  ALLH-ALLOCATION-NO         PIC X(12).
           05  ALLH-HULL-REF              PIC X(16).
           05  ALLH-CREATED-BY            PIC X(12).
           05  ALLH-COUNTRY-CODE          PIC X(2).
           05  ALLH-STATUS-CODE           PIC X(3).
           05  ALLH-CARGO-CLASS           PIC X(4).
           05  ALLH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLH-CANCELLED-FLAG        PIC X.
           05  ALLH-VESSEL-NAME           PIC X(40).
           05  ALLH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLH-TREATY-REF            PIC X(12).
           05  ALLH-INSURED-NAME          PIC X(60).
           05  ALLH-FILLER          PIC X(38).
