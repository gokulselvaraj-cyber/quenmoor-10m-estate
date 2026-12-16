      * ==================================================================
      * COPYBOOK : INCF04C1 - BALTIC FLEET INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCF04C1.
           05  INCF-REC-TYPE        PIC X(2).
           05  INCF-INCIDENT-NO           PIC X(12).
           05  INCF-FLEET-REF             PIC X(10).
           05  INCF-CARGO-CLASS           PIC X(4).
           05  INCF-TREATY-REF            PIC X(12).
           05  INCF-INSURED-NAME          PIC X(60).
           05  INCF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCF-PERIL-CODE            PIC X(4).
           05  INCF-SETTLEMENT-DATE       PIC 9(8).
           05  INCF-SETTLEMENT-DATE-R REDEFINES INCF-SETTLEMENT-DATE.
               10  INCF-YYYY  PIC 9(4).
               10  INCF-MM    PIC 99.
               10  INCF-DD    PIC 99.
           05  INCF-APPROVED-FLAG         PIC X.
           05  INCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCF-COUNTRY-CODE          PIC X(2).
           05  INCF-FILLER          PIC X(17).
