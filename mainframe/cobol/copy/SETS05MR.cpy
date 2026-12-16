      * ==================================================================
      * COPYBOOK : SETS05MR - APAC1STORAGE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETS05MR.
           05  SETS-REC-TYPE        PIC X(2).
           05  SETS-SETTLEMENT-NO         PIC X(12).
           05  SETS-STORAGE-REF           PIC X(16).
           05  SETS-PORT-OF-DISCHARGE     PIC X(5).
           05  SETS-VESSEL-NAME           PIC X(40).
           05  SETS-PORT-OF-LOADING       PIC X(5).
           05  SETS-CREATED-BY            PIC X(12).
           05  SETS-CREATED-TS            PIC X(26).
           05  SETS-SETTLEMENT-DATE       PIC 9(8).
           05  SETS-SETTLEMENT-DATE-R REDEFINES SETS-SETTLEMENT-DATE.
               10  SETS-YYYY  PIC 9(4).
               10  SETS-MM    PIC 99.
               10  SETS-DD    PIC 99.
           05  SETS-TREATY-REF            PIC X(12).
           05  SETS-CONTACT-EMAIL         PIC X(80).
           05  SETS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETS-FILLER          PIC X(19).
