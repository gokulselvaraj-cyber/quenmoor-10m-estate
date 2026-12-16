      * ==================================================================
      * COPYBOOK : ACCL06IM - AMER1LIABILITY ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCL06IM.
           05  ACCL-REC-TYPE        PIC X(2).
           05  ACCL-ACCUMULATION-NO       PIC X(12).
           05  ACCL-LIABILITY-REF         PIC X(10).
           05  ACCL-APPROVED-FLAG         PIC X.
           05  ACCL-EXPIRY-DATE           PIC 9(8).
           05  ACCL-EXPIRY-DATE-R REDEFINES ACCL-EXPIRY-DATE.
               10  ACCL-YYYY  PIC 9(4).
               10  ACCL-MM    PIC 99.
               10  ACCL-DD    PIC 99.
           05  ACCL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCL-LIEN-FLAG             PIC X.
           05  ACCL-VESSEL-NAME           PIC X(40).
           05  ACCL-INSURED-NAME          PIC X(60).
           05  ACCL-FILLER          PIC X(38).
