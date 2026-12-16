      * ==================================================================
      * COPYBOOK : SETF00WR - EMEA FLEET SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETF00WR.
           05  SETF-REC-TYPE        PIC X(2).
           05  SETF-SETTLEMENT-NO         PIC X(12).
           05  SETF-FLEET-REF             PIC X(16).
           05  SETF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETF-PRIORITY              PIC S9(9) COMP.
           05  SETF-APPROVED-FLAG         PIC X.
           05  SETF-SURVEYOR-REF          PIC X(12).
           05  SETF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETF-VOYAGE-REF            PIC X(16).
           05  SETF-UPDATED-TS            PIC X(26).
           05  SETF-BROKER-REF            PIC X(14).
           05  SETF-VESSEL-NAME           PIC X(40).
           05  SETF-CREATED-BY            PIC X(12).
           05  SETF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETF-FILLER          PIC X(19).
