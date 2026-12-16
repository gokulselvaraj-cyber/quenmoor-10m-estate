      * ==================================================================
      * COPYBOOK : ALLR05IA - EMEA1REINSURANCE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLR05IA.
           05  ALLR-REC-TYPE        PIC X(2).
           05  ALLR-ALLOCATION-NO         PIC X(12).
           05  ALLR-REINSURANCE-REF       PIC X(16).
           05  ALLR-APPROVED-FLAG         PIC X.
           05  ALLR-PERIL-CODE            PIC X(4).
           05  ALLR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLR-QUANTITY              PIC S9(9) COMP.
           05  ALLR-SETTLEMENT-DATE       PIC 9(8).
           05  ALLR-SETTLEMENT-DATE-R REDEFINES ALLR-SETTLEMENT-DATE.
               10  ALLR-YYYY  PIC 9(4).
               10  ALLR-MM    PIC 99.
               10  ALLR-DD    PIC 99.
           05  ALLR-REMARKS               PIC X(120).
           05  ALLR-TREATY-REF            PIC X(12).
           05  ALLR-CURRENCY-CODE         PIC X(3).
           05  ALLR-FILLER          PIC X(26).
