      * ==================================================================
      * COPYBOOK : SETF07KR - IBERIA1FLEET SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETF07KR.
           05  SETF-REC-TYPE        PIC X(2).
           05  SETF-SETTLEMENT-NO         PIC X(12).
           05  SETF-FLEET-REF             PIC X(10).
           05  SETF-UPDATED-TS            PIC X(26).
           05  SETF-CANCELLED-FLAG        PIC X.
           05  SETF-PERIL-CODE            PIC X(4).
           05  SETF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETF-SURVEYOR-REF          PIC X(12).
           05  SETF-VESSEL-NAME           PIC X(40).
           05  SETF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETF-CARGO-CLASS           PIC X(4).
           05  SETF-PRIORITY              PIC S9(9) COMP.
           05  SETF-EFFECTIVE-DATE        PIC 9(8).
           05  SETF-EFFECTIVE-DATE-R REDEFINES SETF-EFFECTIVE-DATE.
               10  SETF-YYYY  PIC 9(4).
               10  SETF-MM    PIC 99.
               10  SETF-DD    PIC 99.
           05  SETF-FILLER          PIC X(19).
