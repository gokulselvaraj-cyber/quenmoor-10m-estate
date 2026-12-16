      * ==================================================================
      * COPYBOOK : CURF03OF - GULF FLEET CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURF03OF.
           05  CURF-REC-TYPE        PIC X(2).
           05  CURF-CURRENCY-NO           PIC X(12).
           05  CURF-FLEET-REF             PIC X(10).
           05  CURF-TREATY-REF            PIC X(12).
           05  CURF-CANCELLED-FLAG        PIC X.
           05  CURF-REMARKS               PIC X(120).
           05  CURF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURF-APPROVED-FLAG         PIC X.
           05  CURF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURF-CURRENCY-CODE         PIC X(3).
           05  CURF-CREATED-TS            PIC X(26).
           05  CURF-VESSEL-NAME           PIC X(40).
           05  CURF-FILLER          PIC X(31).
