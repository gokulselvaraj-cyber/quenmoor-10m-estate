      * ==================================================================
      * COPYBOOK : COVL0286 - NORDIC LIABILITY COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVL0286.
           05  COVL-REC-TYPE        PIC X(2).
           05  COVL-COVERAGE-NO           PIC X(12).
           05  COVL-LIABILITY-REF         PIC X(10).
           05  COVL-PORT-OF-LOADING       PIC X(5).
           05  COVL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVL-LINE-COUNT            PIC S9(9) COMP.
           05  COVL-BROKER-REF            PIC X(14).
           05  COVL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVL-CREATED-BY            PIC X(12).
           05  COVL-INSURED-NAME          PIC X(60).
           05  COVL-CONTACT-EMAIL         PIC X(80).
           05  COVL-SURVEYOR-REF          PIC X(12).
           05  COVL-FILLER          PIC X(22).
