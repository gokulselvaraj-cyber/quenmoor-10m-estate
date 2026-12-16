      * ==================================================================
      * COPYBOOK : ALLT010M - EMEA TRANSIT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLT010M.
           05  ALLT-REC-TYPE        PIC X(2).
           05  ALLT-ALLOCATION-NO         PIC X(12).
           05  ALLT-TRANSIT-REF           PIC X(16).
           05  ALLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLT-BROKER-REF            PIC X(14).
           05  ALLT-STATUS-CODE           PIC X(3).
           05  ALLT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLT-CURRENCY-CODE         PIC X(3).
           05  ALLT-APPROVED-FLAG         PIC X.
           05  ALLT-REMARKS               PIC X(120).
           05  ALLT-CARGO-CLASS           PIC X(4).
           05  ALLT-VESSEL-NAME           PIC X(40).
           05  ALLT-FILLER          PIC X(38).
