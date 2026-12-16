      * ==================================================================
      * COPYBOOK : INST00ZM - EMEA TRANSIT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST00ZM.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSPECTION-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(10).
           05  INST-VOYAGE-REF            PIC X(16).
           05  INST-PRIORITY              PIC S9(9) COMP.
           05  INST-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INST-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INST-SETTLEMENT-DATE       PIC 9(8).
           05  INST-SETTLEMENT-DATE-R REDEFINES INST-SETTLEMENT-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-PERIL-CODE            PIC X(4).
           05  INST-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INST-CANCELLED-FLAG        PIC X.
           05  INST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INST-INSURED-NAME          PIC X(60).
           05  INST-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INST-FILLER          PIC X(26).
