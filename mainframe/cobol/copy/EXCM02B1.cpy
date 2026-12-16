      * ==================================================================
      * COPYBOOK : EXCM02B1 - NORDIC MARINE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM02B1.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCLUSION-NO          PIC X(12).
           05  EXCM-MARINE-REF            PIC X(10).
           05  EXCM-SETTLEMENT-DATE       PIC 9(8).
           05  EXCM-SETTLEMENT-DATE-R REDEFINES EXCM-SETTLEMENT-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCM-CANCELLED-FLAG        PIC X.
           05  EXCM-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCM-INSURED-NAME          PIC X(60).
           05  EXCM-VOYAGE-REF            PIC X(16).
           05  EXCM-PORT-OF-LOADING       PIC X(5).
           05  EXCM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCM-TREATY-REF            PIC X(12).
           05  EXCM-FILLER          PIC X(29).
