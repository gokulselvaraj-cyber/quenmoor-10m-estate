      * ==================================================================
      * COPYBOOK : EXCM07RR - IBERIA1MARINE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM07RR.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCESS-NO             PIC X(12).
           05  EXCM-MARINE-REF            PIC X(12).
           05  EXCM-CANCELLED-FLAG        PIC X.
           05  EXCM-VESSEL-NAME           PIC X(40).
           05  EXCM-SETTLEMENT-DATE       PIC 9(8).
           05  EXCM-SETTLEMENT-DATE-R REDEFINES EXCM-SETTLEMENT-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-STATUS-CODE           PIC X(3).
           05  EXCM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCM-PRIORITY              PIC S9(9) COMP.
           05  EXCM-CURRENCY-CODE         PIC X(3).
           05  EXCM-UPDATED-TS            PIC X(26).
           05  EXCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCM-LINE-COUNT            PIC S9(9) COMP.
           05  EXCM-FILLER          PIC X(31).
