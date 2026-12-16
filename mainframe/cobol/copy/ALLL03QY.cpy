      * ==================================================================
      * COPYBOOK : ALLL03QY - GULF LIABILITY ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLL03QY.
           05  ALLL-REC-TYPE        PIC X(2).
           05  ALLL-ALLOCATION-NO         PIC X(12).
           05  ALLL-LIABILITY-REF         PIC X(10).
           05  ALLL-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLL-UPDATED-TS            PIC X(26).
           05  ALLL-SETTLEMENT-DATE       PIC 9(8).
           05  ALLL-SETTLEMENT-DATE-R REDEFINES ALLL-SETTLEMENT-DATE.
               10  ALLL-YYYY  PIC 9(4).
               10  ALLL-MM    PIC 99.
               10  ALLL-DD    PIC 99.
           05  ALLL-TREATY-REF            PIC X(12).
           05  ALLL-BROKER-REF            PIC X(14).
           05  ALLL-CREATED-TS            PIC X(26).
           05  ALLL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLL-VESSEL-NAME           PIC X(40).
           05  ALLL-CANCELLED-FLAG        PIC X.
           05  ALLL-CREATED-BY            PIC X(12).
           05  ALLL-FILLER          PIC X(26).
