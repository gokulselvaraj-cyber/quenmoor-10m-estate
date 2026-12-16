      * ==================================================================
      * COPYBOOK : SETI05L3 - APAC1INLAND SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETI05L3.
           05  SETI-REC-TYPE        PIC X(2).
           05  SETI-SETTLEMENT-NO         PIC X(12).
           05  SETI-INLAND-REF            PIC X(16).
           05  SETI-UPDATED-TS            PIC X(26).
           05  SETI-VOYAGE-REF            PIC X(16).
           05  SETI-STATUS-CODE           PIC X(3).
           05  SETI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETI-CURRENCY-CODE         PIC X(3).
           05  SETI-SURVEYOR-REF          PIC X(12).
           05  SETI-APPROVED-FLAG         PIC X.
           05  SETI-CANCELLED-FLAG        PIC X.
           05  SETI-FILLER          PIC X(31).
