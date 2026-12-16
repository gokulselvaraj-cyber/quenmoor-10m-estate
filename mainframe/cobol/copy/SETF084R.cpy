      * ==================================================================
      * COPYBOOK : SETF084R - GULF1FLEET SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETF084R.
           05  SETF-REC-TYPE        PIC X(2).
           05  SETF-SETTLEMENT-NO         PIC X(12).
           05  SETF-FLEET-REF             PIC X(10).
           05  SETF-STATUS-CODE           PIC X(3).
           05  SETF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETF-QUANTITY              PIC S9(9) COMP.
           05  SETF-TREATY-REF            PIC X(12).
           05  SETF-CREATED-BY            PIC X(12).
           05  SETF-LINE-COUNT            PIC S9(9) COMP.
           05  SETF-SURVEYOR-REF          PIC X(12).
           05  SETF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETF-REMARKS               PIC X(120).
           05  SETF-FILLER          PIC X(19).
