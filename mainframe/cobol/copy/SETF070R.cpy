      * ==================================================================
      * COPYBOOK : SETF070R - NORDIC1FLEET SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETF070R.
           05  SETF-REC-TYPE        PIC X(2).
           05  SETF-SETTLEMENT-NO         PIC X(12).
           05  SETF-FLEET-REF             PIC X(12).
           05  SETF-QUANTITY              PIC S9(9) COMP.
           05  SETF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETF-VESSEL-NAME           PIC X(40).
           05  SETF-CURRENCY-CODE         PIC X(3).
           05  SETF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETF-STATUS-CODE           PIC X(3).
           05  SETF-INSURED-NAME          PIC X(60).
           05  SETF-LIEN-FLAG             PIC X.
           05  SETF-CARGO-CLASS           PIC X(4).
           05  SETF-CREATED-BY            PIC X(12).
           05  SETF-FILLER          PIC X(19).
