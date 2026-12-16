      * ==================================================================
      * COPYBOOK : SETI01P3 - AMER INLAND SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETI01P3.
           05  SETI-REC-TYPE        PIC X(2).
           05  SETI-SETTLEMENT-NO         PIC X(12).
           05  SETI-INLAND-REF            PIC X(12).
           05  SETI-TREATY-REF            PIC X(12).
           05  SETI-SURVEYOR-REF          PIC X(12).
           05  SETI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETI-APPROVED-FLAG         PIC X.
           05  SETI-CARGO-CLASS           PIC X(4).
           05  SETI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETI-PRIORITY              PIC S9(9) COMP.
           05  SETI-FILLER          PIC X(31).
