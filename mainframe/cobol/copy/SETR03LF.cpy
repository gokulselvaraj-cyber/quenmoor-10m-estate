      * ==================================================================
      * COPYBOOK : SETR03LF - GULF REINSURANCE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETR03LF.
           05  SETR-REC-TYPE        PIC X(2).
           05  SETR-SETTLEMENT-NO         PIC X(12).
           05  SETR-REINSURANCE-REF       PIC X(10).
           05  SETR-APPROVED-FLAG         PIC X.
           05  SETR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETR-CURRENCY-CODE         PIC X(3).
           05  SETR-BROKER-REF            PIC X(14).
           05  SETR-CREATED-BY            PIC X(12).
           05  SETR-STATUS-CODE           PIC X(3).
           05  SETR-UPDATED-TS            PIC X(26).
           05  SETR-VOYAGE-REF            PIC X(16).
           05  SETR-FILLER          PIC X(19).
