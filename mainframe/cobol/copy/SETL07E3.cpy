      * ==================================================================
      * COPYBOOK : SETL07E3 - IBERIA1LIABILITY SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETL07E3.
           05  SETL-REC-TYPE        PIC X(2).
           05  SETL-SETTLEMENT-NO         PIC X(12).
           05  SETL-LIABILITY-REF         PIC X(12).
           05  SETL-PRIORITY              PIC S9(9) COMP.
           05  SETL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETL-BROKER-REF            PIC X(14).
           05  SETL-UPDATED-TS            PIC X(26).
           05  SETL-INSURED-NAME          PIC X(60).
           05  SETL-SETTLEMENT-DATE       PIC 9(8).
           05  SETL-SETTLEMENT-DATE-R REDEFINES SETL-SETTLEMENT-DATE.
               10  SETL-YYYY  PIC 9(4).
               10  SETL-MM    PIC 99.
               10  SETL-DD    PIC 99.
           05  SETL-CONTACT-EMAIL         PIC X(80).
           05  SETL-PORT-OF-LOADING       PIC X(5).
           05  SETL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETL-FILLER          PIC X(19).
