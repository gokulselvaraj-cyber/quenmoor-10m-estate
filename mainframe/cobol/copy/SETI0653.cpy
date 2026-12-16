      * ==================================================================
      * COPYBOOK : SETI0653 - AMER1INLAND SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETI0653.
           05  SETI-REC-TYPE        PIC X(2).
           05  SETI-SETTLEMENT-NO         PIC X(12).
           05  SETI-INLAND-REF            PIC X(16).
           05  SETI-VESSEL-NAME           PIC X(40).
           05  SETI-BROKER-REF            PIC X(14).
           05  SETI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETI-QUANTITY              PIC S9(9) COMP.
           05  SETI-PORT-OF-DISCHARGE     PIC X(5).
           05  SETI-EFFECTIVE-DATE        PIC 9(8).
           05  SETI-EFFECTIVE-DATE-R REDEFINES SETI-EFFECTIVE-DATE.
               10  SETI-YYYY  PIC 9(4).
               10  SETI-MM    PIC 99.
               10  SETI-DD    PIC 99.
           05  SETI-UPDATED-TS            PIC X(26).
           05  SETI-CANCELLED-FLAG        PIC X.
           05  SETI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETI-APPROVED-FLAG         PIC X.
           05  SETI-FILLER          PIC X(31).
