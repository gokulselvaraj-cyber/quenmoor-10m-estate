      * ==================================================================
      * COPYBOOK : ADJP02Y2 - IBERIA PROJECT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJP02Y2.
           05  ADJP-REC-TYPE        PIC X(2).
           05  ADJP-ADJUSTER-NO           PIC X(12).
           05  ADJP-PROJECT-REF           PIC X(10).
           05  ADJP-EXPIRY-DATE           PIC 9(8).
           05  ADJP-EXPIRY-DATE-R REDEFINES ADJP-EXPIRY-DATE.
               10  ADJP-YYYY  PIC 9(4).
               10  ADJP-MM    PIC 99.
               10  ADJP-DD    PIC 99.
           05  ADJP-TREATY-REF            PIC X(12).
           05  ADJP-VESSEL-NAME           PIC X(40).
           05  ADJP-COUNTRY-CODE          PIC X(2).
           05  ADJP-UPDATED-TS            PIC X(26).
           05  ADJP-QUANTITY              PIC S9(9) COMP.
           05  ADJP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJP-PERIL-CODE            PIC X(4).
           05  ADJP-APPROVED-FLAG         PIC X.
           05  ADJP-SETTLEMENT-DATE       PIC 9(8).
           05  ADJP-SETTLEMENT-DATE-R REDEFINES ADJP-SETTLEMENT-DATE.
               10  ADJP-YYYY  PIC 9(4).
               10  ADJP-MM    PIC 99.
               10  ADJP-DD    PIC 99.
           05  ADJP-FILLER          PIC X(18).
