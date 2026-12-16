      * ==================================================================
      * COPYBOOK : ADJP06A2 - AMER1PROJECT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJP06A2.
           05  ADJP-REC-TYPE        PIC X(2).
           05  ADJP-ADJUSTER-NO           PIC X(12).
           05  ADJP-PROJECT-REF           PIC X(12).
           05  ADJP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJP-CARGO-CLASS           PIC X(4).
           05  ADJP-PORT-OF-LOADING       PIC X(5).
           05  ADJP-APPROVED-FLAG         PIC X.
           05  ADJP-CONTACT-EMAIL         PIC X(80).
           05  ADJP-PRIORITY              PIC S9(9) COMP.
           05  ADJP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJP-CURRENCY-CODE         PIC X(3).
           05  ADJP-FILLER          PIC X(18).
