      * ==================================================================
      * COPYBOOK : BORF079X - IBERIA1FLEET BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORF079X.
           05  BORF-REC-TYPE        PIC X(2).
           05  BORF-BORDEREAU-NO          PIC X(12).
           05  BORF-FLEET-REF             PIC X(10).
           05  BORF-SURVEYOR-REF          PIC X(12).
           05  BORF-PORT-OF-LOADING       PIC X(5).
           05  BORF-TREATY-REF            PIC X(12).
           05  BORF-PORT-OF-DISCHARGE     PIC X(5).
           05  BORF-PERIL-CODE            PIC X(4).
           05  BORF-BROKER-REF            PIC X(14).
           05  BORF-SETTLEMENT-DATE       PIC 9(8).
           05  BORF-SETTLEMENT-DATE-R REDEFINES BORF-SETTLEMENT-DATE.
               10  BORF-YYYY  PIC 9(4).
               10  BORF-MM    PIC 99.
               10  BORF-DD    PIC 99.
           05  BORF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORF-FILLER          PIC X(37).
