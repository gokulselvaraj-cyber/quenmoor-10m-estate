      * ==================================================================
      * COPYBOOK : CLAC04YD - LEVANT CARGO CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC04YD.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAIM-NO              PIC X(12).
           05  CLAC-CARGO-REF             PIC X(10).
           05  CLAC-PRIORITY              PIC S9(9) COMP.
           05  CLAC-CREATED-BY            PIC X(12).
           05  CLAC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAC-TREATY-REF            PIC X(12).
           05  CLAC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAC-INSURED-NAME          PIC X(60).
           05  CLAC-FILLER          PIC X(29).
