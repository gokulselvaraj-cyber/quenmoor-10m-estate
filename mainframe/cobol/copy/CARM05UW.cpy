      * ==================================================================
      * COPYBOOK : CARM05UW - APAC1MARINE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARM05UW.
           05  CARM-REC-TYPE        PIC X(2).
           05  CARM-CARRIER-NO            PIC X(12).
           05  CARM-MARINE-REF            PIC X(12).
           05  CARM-CARGO-CLASS           PIC X(4).
           05  CARM-SETTLEMENT-DATE       PIC 9(8).
           05  CARM-SETTLEMENT-DATE-R REDEFINES CARM-SETTLEMENT-DATE.
               10  CARM-YYYY  PIC 9(4).
               10  CARM-MM    PIC 99.
               10  CARM-DD    PIC 99.
           05  CARM-CANCELLED-FLAG        PIC X.
           05  CARM-CONTACT-EMAIL         PIC X(80).
           05  CARM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARM-VESSEL-NAME           PIC X(40).
           05  CARM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARM-PRIORITY              PIC S9(9) COMP.
           05  CARM-CURRENCY-CODE         PIC X(3).
           05  CARM-FILLER          PIC X(24).
