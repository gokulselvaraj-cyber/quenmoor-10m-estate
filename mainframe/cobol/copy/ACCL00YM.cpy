      * ==================================================================
      * COPYBOOK : ACCL00YM - EMEA LIABILITY ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCL00YM.
           05  ACCL-REC-TYPE        PIC X(2).
           05  ACCL-ACCUMULATION-NO       PIC X(12).
           05  ACCL-LIABILITY-REF         PIC X(12).
           05  ACCL-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCL-UPDATED-TS            PIC X(26).
           05  ACCL-CREATED-TS            PIC X(26).
           05  ACCL-EFFECTIVE-DATE        PIC 9(8).
           05  ACCL-EFFECTIVE-DATE-R REDEFINES ACCL-EFFECTIVE-DATE.
               10  ACCL-YYYY  PIC 9(4).
               10  ACCL-MM    PIC 99.
               10  ACCL-DD    PIC 99.
           05  ACCL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCL-LIEN-FLAG             PIC X.
           05  ACCL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCL-FILLER          PIC X(38).
