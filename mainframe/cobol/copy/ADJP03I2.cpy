      * ==================================================================
      * COPYBOOK : ADJP03I2 - GULF PROJECT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJP03I2.
           05  ADJP-REC-TYPE        PIC X(2).
           05  ADJP-ADJUSTER-NO           PIC X(12).
           05  ADJP-PROJECT-REF           PIC X(12).
           05  ADJP-INSURED-NAME          PIC X(60).
           05  ADJP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJP-SETTLEMENT-DATE       PIC 9(8).
           05  ADJP-SETTLEMENT-DATE-R REDEFINES ADJP-SETTLEMENT-DATE.
               10  ADJP-YYYY  PIC 9(4).
               10  ADJP-MM    PIC 99.
               10  ADJP-DD    PIC 99.
           05  ADJP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJP-REMARKS               PIC X(120).
           05  ADJP-CURRENCY-CODE         PIC X(3).
           05  ADJP-UPDATED-TS            PIC X(26).
           05  ADJP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJP-FILLER          PIC X(18).
