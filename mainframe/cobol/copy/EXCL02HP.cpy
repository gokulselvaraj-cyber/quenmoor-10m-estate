      * ==================================================================
      * COPYBOOK : EXCL02HP - NORDIC LIABILITY EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL02HP.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCLUSION-NO          PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(12).
           05  EXCL-INSURED-NAME          PIC X(60).
           05  EXCL-CURRENCY-CODE         PIC X(3).
           05  EXCL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCL-APPROVED-FLAG         PIC X.
           05  EXCL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCL-BROKER-REF            PIC X(14).
           05  EXCL-FILLER          PIC X(29).
