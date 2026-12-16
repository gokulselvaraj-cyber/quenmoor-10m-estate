      * ==================================================================
      * COPYBOOK : EXCM00JR - MARINE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM00JR.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCESS-NO             PIC X(12).
           05  EXCM-MARINE-REF            PIC X(12).
           05  EXCM-LINE-COUNT            PIC S9(9) COMP.
           05  EXCM-SETTLEMENT-DATE       PIC 9(8).
           05  EXCM-SETTLEMENT-DATE-R REDEFINES EXCM-SETTLEMENT-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCM-VESSEL-NAME           PIC X(40).
           05  EXCM-EXPIRY-DATE           PIC 9(8).
           05  EXCM-EXPIRY-DATE-R REDEFINES EXCM-EXPIRY-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCM-INSURED-NAME          PIC X(60).
           05  EXCM-CANCELLED-FLAG        PIC X.
           05  EXCM-PRIORITY              PIC S9(9) COMP.
           05  EXCM-CREATED-BY            PIC X(12).
           05  EXCM-FILLER          PIC X(31).
