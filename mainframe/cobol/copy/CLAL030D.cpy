      * ==================================================================
      * COPYBOOK : CLAL030D - IBERIA LIABILITY CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL030D.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAIM-NO              PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(12).
           05  CLAL-VESSEL-NAME           PIC X(40).
           05  CLAL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAL-CARGO-CLASS           PIC X(4).
           05  CLAL-PERIL-CODE            PIC X(4).
           05  CLAL-SETTLEMENT-DATE       PIC 9(8).
           05  CLAL-SETTLEMENT-DATE-R REDEFINES CLAL-SETTLEMENT-DATE.
               10  CLAL-YYYY  PIC 9(4).
               10  CLAL-MM    PIC 99.
               10  CLAL-DD    PIC 99.
           05  CLAL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAL-TREATY-REF            PIC X(12).
           05  CLAL-APPROVED-FLAG         PIC X.
           05  CLAL-REMARKS               PIC X(120).
           05  CLAL-LINE-COUNT            PIC S9(9) COMP.
           05  CLAL-VOYAGE-REF            PIC X(16).
           05  CLAL-EFFECTIVE-DATE        PIC 9(8).
           05  CLAL-EFFECTIVE-DATE-R REDEFINES CLAL-EFFECTIVE-DATE.
               10  CLAL-YYYY  PIC 9(4).
               10  CLAL-MM    PIC 99.
               10  CLAL-DD    PIC 99.
           05  CLAL-FILLER          PIC X(29).
