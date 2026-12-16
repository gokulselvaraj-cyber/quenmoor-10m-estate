      * ==================================================================
      * COPYBOOK : EXCF04WD - LEVANT FLEET EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF04WD.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCLUSION-NO          PIC X(12).
           05  EXCF-FLEET-REF             PIC X(10).
           05  EXCF-VESSEL-NAME           PIC X(40).
           05  EXCF-PRIORITY              PIC S9(9) COMP.
           05  EXCF-PORT-OF-LOADING       PIC X(5).
           05  EXCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCF-CREATED-TS            PIC X(26).
           05  EXCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCF-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCF-APPROVED-FLAG         PIC X.
           05  EXCF-SETTLEMENT-DATE       PIC 9(8).
           05  EXCF-SETTLEMENT-DATE-R REDEFINES EXCF-SETTLEMENT-DATE.
               10  EXCF-YYYY  PIC 9(4).
               10  EXCF-MM    PIC 99.
               10  EXCF-DD    PIC 99.
           05  EXCF-SURVEYOR-REF          PIC X(12).
           05  EXCF-FILLER          PIC X(29).
