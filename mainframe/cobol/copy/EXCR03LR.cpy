      * ==================================================================
      * COPYBOOK : EXCR03LR - GULF REINSURANCE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR03LR.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCESS-NO             PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(16).
           05  EXCR-STATUS-CODE           PIC X(3).
           05  EXCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCR-APPROVED-FLAG         PIC X.
           05  EXCR-INSURED-NAME          PIC X(60).
           05  EXCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCR-CURRENCY-CODE         PIC X(3).
           05  EXCR-CANCELLED-FLAG        PIC X.
           05  EXCR-FILLER          PIC X(31).
