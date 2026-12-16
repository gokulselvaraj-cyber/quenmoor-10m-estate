      * ==================================================================
      * COPYBOOK : SETL0423 - BALTIC LIABILITY SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETL0423.
           05  SETL-REC-TYPE        PIC X(2).
           05  SETL-SETTLEMENT-NO         PIC X(12).
           05  SETL-LIABILITY-REF         PIC X(10).
           05  SETL-PORT-OF-DISCHARGE     PIC X(5).
           05  SETL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETL-BROKER-REF            PIC X(14).
           05  SETL-PORT-OF-LOADING       PIC X(5).
           05  SETL-CONTACT-EMAIL         PIC X(80).
           05  SETL-TREATY-REF            PIC X(12).
           05  SETL-INSURED-NAME          PIC X(60).
           05  SETL-CANCELLED-FLAG        PIC X.
           05  SETL-FILLER          PIC X(19).
