      * ==================================================================
      * COPYBOOK : RECI04S8 - LEVANT INLAND RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI04S8.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECOVERY-NO           PIC X(12).
           05  RECI-INLAND-REF            PIC X(10).
           05  RECI-PRIORITY              PIC S9(9) COMP.
           05  RECI-APPROVED-FLAG         PIC X.
           05  RECI-CANCELLED-FLAG        PIC X.
           05  RECI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECI-PORT-OF-DISCHARGE     PIC X(5).
           05  RECI-CARGO-CLASS           PIC X(4).
           05  RECI-VOYAGE-REF            PIC X(16).
           05  RECI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECI-SETTLEMENT-DATE       PIC 9(8).
           05  RECI-SETTLEMENT-DATE-R REDEFINES RECI-SETTLEMENT-DATE.
               10  RECI-YYYY  PIC 9(4).
               10  RECI-MM    PIC 99.
               10  RECI-DD    PIC 99.
           05  RECI-FILLER          PIC X(24).
