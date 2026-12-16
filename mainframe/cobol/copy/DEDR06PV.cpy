      * ==================================================================
      * COPYBOOK : DEDR06PV - NORDIC1REINSURANCE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDR06PV.
           05  DEDR-REC-TYPE        PIC X(2).
           05  DEDR-DEDUCTIBLE-NO         PIC X(12).
           05  DEDR-REINSURANCE-REF       PIC X(16).
           05  DEDR-LINE-COUNT            PIC S9(9) COMP.
           05  DEDR-CANCELLED-FLAG        PIC X.
           05  DEDR-EFFECTIVE-DATE        PIC 9(8).
           05  DEDR-EFFECTIVE-DATE-R REDEFINES DEDR-EFFECTIVE-DATE.
               10  DEDR-YYYY  PIC 9(4).
               10  DEDR-MM    PIC 99.
               10  DEDR-DD    PIC 99.
           05  DEDR-VESSEL-NAME           PIC X(40).
           05  DEDR-SURVEYOR-REF          PIC X(12).
           05  DEDR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDR-FILLER          PIC X(35).
