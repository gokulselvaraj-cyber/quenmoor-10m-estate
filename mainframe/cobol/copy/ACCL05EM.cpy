      * ==================================================================
      * COPYBOOK : ACCL05EM - EMEA1LIABILITY ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCL05EM.
           05  ACCL-REC-TYPE        PIC X(2).
           05  ACCL-ACCUMULATION-NO       PIC X(12).
           05  ACCL-LIABILITY-REF         PIC X(10).
           05  ACCL-CREATED-TS            PIC X(26).
           05  ACCL-VESSEL-NAME           PIC X(40).
           05  ACCL-LIEN-FLAG             PIC X.
           05  ACCL-PERIL-CODE            PIC X(4).
           05  ACCL-UPDATED-TS            PIC X(26).
           05  ACCL-INSURED-NAME          PIC X(60).
           05  ACCL-SETTLEMENT-DATE       PIC 9(8).
           05  ACCL-SETTLEMENT-DATE-R REDEFINES ACCL-SETTLEMENT-DATE.
               10  ACCL-YYYY  PIC 9(4).
               10  ACCL-MM    PIC 99.
               10  ACCL-DD    PIC 99.
           05  ACCL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCL-FILLER          PIC X(38).
