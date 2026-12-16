      * ==================================================================
      * COPYBOOK : SETF01GR - APAC FLEET SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETF01GR.
           05  SETF-REC-TYPE        PIC X(2).
           05  SETF-SETTLEMENT-NO         PIC X(12).
           05  SETF-FLEET-REF             PIC X(16).
           05  SETF-CREATED-TS            PIC X(26).
           05  SETF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETF-CANCELLED-FLAG        PIC X.
           05  SETF-PERIL-CODE            PIC X(4).
           05  SETF-UPDATED-TS            PIC X(26).
           05  SETF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETF-VESSEL-NAME           PIC X(40).
           05  SETF-FILLER          PIC X(19).
