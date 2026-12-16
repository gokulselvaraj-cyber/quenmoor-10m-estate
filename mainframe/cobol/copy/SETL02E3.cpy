      * ==================================================================
      * COPYBOOK : SETL02E3 - NORDIC LIABILITY SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETL02E3.
           05  SETL-REC-TYPE        PIC X(2).
           05  SETL-SETTLEMENT-NO         PIC X(12).
           05  SETL-LIABILITY-REF         PIC X(10).
           05  SETL-PORT-OF-DISCHARGE     PIC X(5).
           05  SETL-CREATED-BY            PIC X(12).
           05  SETL-QUANTITY              PIC S9(9) COMP.
           05  SETL-PORT-OF-LOADING       PIC X(5).
           05  SETL-INSURED-NAME          PIC X(60).
           05  SETL-SURVEYOR-REF          PIC X(12).
           05  SETL-VESSEL-NAME           PIC X(40).
           05  SETL-CANCELLED-FLAG        PIC X.
           05  SETL-CREATED-TS            PIC X(26).
           05  SETL-LINE-COUNT            PIC S9(9) COMP.
           05  SETL-FILLER          PIC X(19).
