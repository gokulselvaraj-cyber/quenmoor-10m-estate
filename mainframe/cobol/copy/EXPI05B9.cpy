      * ==================================================================
      * COPYBOOK : EXPI05B9 - EMEA1INLAND EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPI05B9.
           05  EXPI-REC-TYPE        PIC X(2).
           05  EXPI-EXPOSURE-NO           PIC X(12).
           05  EXPI-INLAND-REF            PIC X(12).
           05  EXPI-APPROVED-FLAG         PIC X.
           05  EXPI-CREATED-BY            PIC X(12).
           05  EXPI-REMARKS               PIC X(120).
           05  EXPI-CANCELLED-FLAG        PIC X.
           05  EXPI-EFFECTIVE-DATE        PIC 9(8).
           05  EXPI-EFFECTIVE-DATE-R REDEFINES EXPI-EFFECTIVE-DATE.
               10  EXPI-YYYY  PIC 9(4).
               10  EXPI-MM    PIC 99.
               10  EXPI-DD    PIC 99.
           05  EXPI-VOYAGE-REF            PIC X(16).
           05  EXPI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPI-SURVEYOR-REF          PIC X(12).
           05  EXPI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPI-FILLER          PIC X(37).
