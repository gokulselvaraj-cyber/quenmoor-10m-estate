      * ==================================================================
      * COPYBOOK : LINT02B6 - NORDIC TRANSIT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINT02B6.
           05  LINT-REC-TYPE        PIC X(2).
           05  LINT-LINESLIP-NO           PIC X(12).
           05  LINT-TRANSIT-REF           PIC X(10).
           05  LINT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINT-APPROVED-FLAG         PIC X.
           05  LINT-LINE-COUNT            PIC S9(9) COMP.
           05  LINT-REMARKS               PIC X(120).
           05  LINT-INSURED-NAME          PIC X(60).
           05  LINT-COUNTRY-CODE          PIC X(2).
           05  LINT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINT-VESSEL-NAME           PIC X(40).
           05  LINT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINT-FILLER          PIC X(34).
