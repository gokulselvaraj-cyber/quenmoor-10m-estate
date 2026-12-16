      * ==================================================================
      * COPYBOOK : TREL05GW - EMEA1LIABILITY TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREL05GW.
           05  TREL-REC-TYPE        PIC X(2).
           05  TREL-TREATY-NO             PIC X(12).
           05  TREL-LIABILITY-REF         PIC X(12).
           05  TREL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREL-UPDATED-TS            PIC X(26).
           05  TREL-QUANTITY              PIC S9(9) COMP.
           05  TREL-APPROVED-FLAG         PIC X.
           05  TREL-INSURED-NAME          PIC X(60).
           05  TREL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREL-STATUS-CODE           PIC X(3).
           05  TREL-PORT-OF-DISCHARGE     PIC X(5).
           05  TREL-CREATED-TS            PIC X(26).
           05  TREL-EFFECTIVE-DATE        PIC 9(8).
           05  TREL-EFFECTIVE-DATE-R REDEFINES TREL-EFFECTIVE-DATE.
               10  TREL-YYYY  PIC 9(4).
               10  TREL-MM    PIC 99.
               10  TREL-DD    PIC 99.
           05  TREL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREL-FILLER          PIC X(24).
