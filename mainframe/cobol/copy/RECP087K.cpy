      * ==================================================================
      * COPYBOOK : RECP087K - GULF1PROJECT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP087K.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECOVERY-NO           PIC X(12).
           05  RECP-PROJECT-REF           PIC X(16).
           05  RECP-PORT-OF-DISCHARGE     PIC X(5).
           05  RECP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECP-CREATED-BY            PIC X(12).
           05  RECP-VOYAGE-REF            PIC X(16).
           05  RECP-SURVEYOR-REF          PIC X(12).
           05  RECP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECP-SETTLEMENT-DATE       PIC 9(8).
           05  RECP-SETTLEMENT-DATE-R REDEFINES RECP-SETTLEMENT-DATE.
               10  RECP-YYYY  PIC 9(4).
               10  RECP-MM    PIC 99.
               10  RECP-DD    PIC 99.
           05  RECP-INSURED-NAME          PIC X(60).
           05  RECP-UPDATED-TS            PIC X(26).
           05  RECP-FILLER          PIC X(24).
