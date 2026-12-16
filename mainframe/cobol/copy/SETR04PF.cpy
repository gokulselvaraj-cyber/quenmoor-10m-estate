      * ==================================================================
      * COPYBOOK : SETR04PF - LEVANT REINSURANCE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETR04PF.
           05  SETR-REC-TYPE        PIC X(2).
           05  SETR-SETTLEMENT-NO         PIC X(12).
           05  SETR-REINSURANCE-REF       PIC X(12).
           05  SETR-PRIORITY              PIC S9(9) COMP.
           05  SETR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETR-APPROVED-FLAG         PIC X.
           05  SETR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETR-CANCELLED-FLAG        PIC X.
           05  SETR-LINE-COUNT            PIC S9(9) COMP.
           05  SETR-FILLER          PIC X(19).
