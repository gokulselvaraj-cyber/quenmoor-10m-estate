      * ==================================================================
      * COPYBOOK : SETF034R - IBERIA FLEET SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETF034R.
           05  SETF-REC-TYPE        PIC X(2).
           05  SETF-SETTLEMENT-NO         PIC X(12).
           05  SETF-FLEET-REF             PIC X(16).
           05  SETF-VESSEL-NAME           PIC X(40).
           05  SETF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETF-INSURED-NAME          PIC X(60).
           05  SETF-COUNTRY-CODE          PIC X(2).
           05  SETF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETF-CREATED-TS            PIC X(26).
           05  SETF-EXPIRY-DATE           PIC 9(8).
           05  SETF-EXPIRY-DATE-R REDEFINES SETF-EXPIRY-DATE.
               10  SETF-YYYY  PIC 9(4).
               10  SETF-MM    PIC 99.
               10  SETF-DD    PIC 99.
           05  SETF-FILLER          PIC X(19).
