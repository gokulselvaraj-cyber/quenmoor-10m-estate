      * ==================================================================
      * COPYBOOK : RECB0168 - APAC BROKER RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB0168.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECOVERY-NO           PIC X(12).
           05  RECB-BROKER-REF            PIC X(10).
           05  RECB-APPROVED-FLAG         PIC X.
           05  RECB-PRIORITY              PIC S9(9) COMP.
           05  RECB-SETTLEMENT-DATE       PIC 9(8).
           05  RECB-SETTLEMENT-DATE-R REDEFINES RECB-SETTLEMENT-DATE.
               10  RECB-YYYY  PIC 9(4).
               10  RECB-MM    PIC 99.
               10  RECB-DD    PIC 99.
           05  RECB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECB-TREATY-REF            PIC X(12).
           05  RECB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECB-QUANTITY              PIC S9(9) COMP.
           05  RECB-FILLER          PIC X(24).
