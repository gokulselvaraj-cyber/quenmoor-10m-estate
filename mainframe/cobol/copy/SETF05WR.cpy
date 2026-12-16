      * ==================================================================
      * COPYBOOK : SETF05WR - APAC1FLEET SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETF05WR.
           05  SETF-REC-TYPE        PIC X(2).
           05  SETF-SETTLEMENT-NO         PIC X(12).
           05  SETF-FLEET-REF             PIC X(16).
           05  SETF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETF-VESSEL-NAME           PIC X(40).
           05  SETF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETF-EXPIRY-DATE           PIC 9(8).
           05  SETF-EXPIRY-DATE-R REDEFINES SETF-EXPIRY-DATE.
               10  SETF-YYYY  PIC 9(4).
               10  SETF-MM    PIC 99.
               10  SETF-DD    PIC 99.
           05  SETF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETF-STATUS-CODE           PIC X(3).
           05  SETF-CARGO-CLASS           PIC X(4).
           05  SETF-CREATED-TS            PIC X(26).
           05  SETF-REMARKS               PIC X(120).
           05  SETF-QUANTITY              PIC S9(9) COMP.
           05  SETF-CURRENCY-CODE         PIC X(3).
           05  SETF-FILLER          PIC X(19).
