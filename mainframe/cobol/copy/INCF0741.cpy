      * ==================================================================
      * COPYBOOK : INCF0741 - NORDIC1FLEET INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCF0741.
           05  INCF-REC-TYPE        PIC X(2).
           05  INCF-INCIDENT-NO           PIC X(12).
           05  INCF-FLEET-REF             PIC X(10).
           05  INCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCF-SURVEYOR-REF          PIC X(12).
           05  INCF-EFFECTIVE-DATE        PIC 9(8).
           05  INCF-EFFECTIVE-DATE-R REDEFINES INCF-EFFECTIVE-DATE.
               10  INCF-YYYY  PIC 9(4).
               10  INCF-MM    PIC 99.
               10  INCF-DD    PIC 99.
           05  INCF-SETTLEMENT-DATE       PIC 9(8).
           05  INCF-SETTLEMENT-DATE-R REDEFINES INCF-SETTLEMENT-DATE.
               10  INCF-YYYY  PIC 9(4).
               10  INCF-MM    PIC 99.
               10  INCF-DD    PIC 99.
           05  INCF-CURRENCY-CODE         PIC X(3).
           05  INCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCF-VESSEL-NAME           PIC X(40).
           05  INCF-LINE-COUNT            PIC S9(9) COMP.
           05  INCF-FILLER          PIC X(17).
