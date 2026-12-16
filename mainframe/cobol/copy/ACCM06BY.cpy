      * ==================================================================
      * COPYBOOK : ACCM06BY - AMER1MARINE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCM06BY.
           05  ACCM-REC-TYPE        PIC X(2).
           05  ACCM-ACCUMULATION-NO       PIC X(12).
           05  ACCM-MARINE-REF            PIC X(10).
           05  ACCM-LINE-COUNT            PIC S9(9) COMP.
           05  ACCM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCM-SETTLEMENT-DATE       PIC 9(8).
           05  ACCM-SETTLEMENT-DATE-R REDEFINES ACCM-SETTLEMENT-DATE.
               10  ACCM-YYYY  PIC 9(4).
               10  ACCM-MM    PIC 99.
               10  ACCM-DD    PIC 99.
           05  ACCM-VESSEL-NAME           PIC X(40).
           05  ACCM-APPROVED-FLAG         PIC X.
           05  ACCM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCM-INSURED-NAME          PIC X(60).
           05  ACCM-PERIL-CODE            PIC X(4).
           05  ACCM-STATUS-CODE           PIC X(3).
           05  ACCM-PORT-OF-LOADING       PIC X(5).
           05  ACCM-FILLER          PIC X(38).
