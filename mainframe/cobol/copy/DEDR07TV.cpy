      * ==================================================================
      * COPYBOOK : DEDR07TV - GULF1REINSURANCE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDR07TV.
           05  DEDR-REC-TYPE        PIC X(2).
           05  DEDR-DEDUCTIBLE-NO         PIC X(12).
           05  DEDR-REINSURANCE-REF       PIC X(12).
           05  DEDR-CARGO-CLASS           PIC X(4).
           05  DEDR-VOYAGE-REF            PIC X(16).
           05  DEDR-PRIORITY              PIC S9(9) COMP.
           05  DEDR-QUANTITY              PIC S9(9) COMP.
           05  DEDR-SURVEYOR-REF          PIC X(12).
           05  DEDR-STATUS-CODE           PIC X(3).
           05  DEDR-SETTLEMENT-DATE       PIC 9(8).
           05  DEDR-SETTLEMENT-DATE-R REDEFINES DEDR-SETTLEMENT-DATE.
               10  DEDR-YYYY  PIC 9(4).
               10  DEDR-MM    PIC 99.
               10  DEDR-DD    PIC 99.
           05  DEDR-VESSEL-NAME           PIC X(40).
           05  DEDR-REMARKS               PIC X(120).
           05  DEDR-FILLER          PIC X(35).
