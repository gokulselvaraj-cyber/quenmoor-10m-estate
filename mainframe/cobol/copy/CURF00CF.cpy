      * ==================================================================
      * COPYBOOK : CURF00CF - FLEET CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURF00CF.
           05  CURF-REC-TYPE        PIC X(2).
           05  CURF-CURRENCY-NO           PIC X(12).
           05  CURF-FLEET-REF             PIC X(12).
           05  CURF-CURRENCY-CODE         PIC X(3).
           05  CURF-CREATED-TS            PIC X(26).
           05  CURF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURF-CANCELLED-FLAG        PIC X.
           05  CURF-CREATED-BY            PIC X(12).
           05  CURF-STATUS-CODE           PIC X(3).
           05  CURF-TREATY-REF            PIC X(12).
           05  CURF-QUANTITY              PIC S9(9) COMP.
           05  CURF-LINE-COUNT            PIC S9(9) COMP.
           05  CURF-APPROVED-FLAG         PIC X.
           05  CURF-FILLER          PIC X(31).
