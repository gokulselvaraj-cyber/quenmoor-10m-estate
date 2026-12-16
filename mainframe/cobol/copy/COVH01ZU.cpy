      * ==================================================================
      * COPYBOOK : COVH01ZU - AMER HULL COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVH01ZU.
           05  COVH-REC-TYPE        PIC X(2).
           05  COVH-COVERAGE-NO           PIC X(12).
           05  COVH-HULL-REF              PIC X(16).
           05  COVH-REMARKS               PIC X(120).
           05  COVH-CREATED-BY            PIC X(12).
           05  COVH-CREATED-TS            PIC X(26).
           05  COVH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVH-TREATY-REF            PIC X(12).
           05  COVH-CONTACT-EMAIL         PIC X(80).
           05  COVH-FILLER          PIC X(34).
