      * ==================================================================
      * COPYBOOK : RECR06OK - NORDIC1REINSURANCE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR06OK.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECOVERY-NO           PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(12).
           05  RECR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECR-APPROVED-FLAG         PIC X.
           05  RECR-QUANTITY              PIC S9(9) COMP.
           05  RECR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECR-SETTLEMENT-DATE       PIC 9(8).
           05  RECR-SETTLEMENT-DATE-R REDEFINES RECR-SETTLEMENT-DATE.
               10  RECR-YYYY  PIC 9(4).
               10  RECR-MM    PIC 99.
               10  RECR-DD    PIC 99.
           05  RECR-CREATED-TS            PIC X(26).
           05  RECR-EXPIRY-DATE           PIC 9(8).
           05  RECR-EXPIRY-DATE-R REDEFINES RECR-EXPIRY-DATE.
               10  RECR-YYYY  PIC 9(4).
               10  RECR-MM    PIC 99.
               10  RECR-DD    PIC 99.
           05  RECR-FILLER          PIC X(36).
