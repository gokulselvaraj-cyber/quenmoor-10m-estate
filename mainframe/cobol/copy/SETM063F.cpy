      * ==================================================================
      * COPYBOOK : SETM063F - APAC1MARINE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETM063F.
           05  SETM-REC-TYPE        PIC X(2).
           05  SETM-SETTLEMENT-NO         PIC X(12).
           05  SETM-MARINE-REF            PIC X(16).
           05  SETM-REMARKS               PIC X(120).
           05  SETM-APPROVED-FLAG         PIC X.
           05  SETM-CREATED-TS            PIC X(26).
           05  SETM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETM-VESSEL-NAME           PIC X(40).
           05  SETM-QUANTITY              PIC S9(9) COMP.
           05  SETM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETM-STATUS-CODE           PIC X(3).
           05  SETM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETM-CANCELLED-FLAG        PIC X.
           05  SETM-UPDATED-TS            PIC X(26).
           05  SETM-EXPIRY-DATE           PIC 9(8).
           05  SETM-EXPIRY-DATE-R REDEFINES SETM-EXPIRY-DATE.
               10  SETM-YYYY  PIC 9(4).
               10  SETM-MM    PIC 99.
               10  SETM-DD    PIC 99.
           05  SETM-FILLER          PIC X(19).
