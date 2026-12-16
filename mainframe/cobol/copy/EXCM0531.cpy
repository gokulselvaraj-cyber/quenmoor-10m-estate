      * ==================================================================
      * COPYBOOK : EXCM0531 - EMEA1MARINE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM0531.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCLUSION-NO          PIC X(12).
           05  EXCM-MARINE-REF            PIC X(10).
           05  EXCM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCM-PERIL-CODE            PIC X(4).
           05  EXCM-LINE-COUNT            PIC S9(9) COMP.
           05  EXCM-PRIORITY              PIC S9(9) COMP.
           05  EXCM-INSURED-NAME          PIC X(60).
           05  EXCM-TREATY-REF            PIC X(12).
           05  EXCM-PORT-OF-LOADING       PIC X(5).
           05  EXCM-REMARKS               PIC X(120).
           05  EXCM-LIEN-FLAG             PIC X.
           05  EXCM-BROKER-REF            PIC X(14).
           05  EXCM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCM-SETTLEMENT-DATE       PIC 9(8).
           05  EXCM-SETTLEMENT-DATE-R REDEFINES EXCM-SETTLEMENT-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-FILLER          PIC X(29).
