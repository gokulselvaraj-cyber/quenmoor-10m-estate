      * ==================================================================
      * COPYBOOK : INCF05G1 - EMEA1FLEET INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCF05G1.
           05  INCF-REC-TYPE        PIC X(2).
           05  INCF-INCIDENT-NO           PIC X(12).
           05  INCF-FLEET-REF             PIC X(10).
           05  INCF-LINE-COUNT            PIC S9(9) COMP.
           05  INCF-TREATY-REF            PIC X(12).
           05  INCF-PRIORITY              PIC S9(9) COMP.
           05  INCF-CREATED-TS            PIC X(26).
           05  INCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCF-CANCELLED-FLAG        PIC X.
           05  INCF-INSURED-NAME          PIC X(60).
           05  INCF-SURVEYOR-REF          PIC X(12).
           05  INCF-FILLER          PIC X(17).
