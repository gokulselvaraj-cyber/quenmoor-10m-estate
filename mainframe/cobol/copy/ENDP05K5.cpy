      * ==================================================================
      * COPYBOOK : ENDP05K5 - APAC1PROJECT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDP05K5.
           05  ENDP-REC-TYPE        PIC X(2).
           05  ENDP-ENDORSEMENT-NO        PIC X(12).
           05  ENDP-PROJECT-REF           PIC X(12).
           05  ENDP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDP-CARGO-CLASS           PIC X(4).
           05  ENDP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDP-EFFECTIVE-DATE        PIC 9(8).
           05  ENDP-EFFECTIVE-DATE-R REDEFINES ENDP-EFFECTIVE-DATE.
               10  ENDP-YYYY  PIC 9(4).
               10  ENDP-MM    PIC 99.
               10  ENDP-DD    PIC 99.
           05  ENDP-REMARKS               PIC X(120).
           05  ENDP-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDP-PORT-OF-LOADING       PIC X(5).
           05  ENDP-SETTLEMENT-DATE       PIC 9(8).
           05  ENDP-SETTLEMENT-DATE-R REDEFINES ENDP-SETTLEMENT-DATE.
               10  ENDP-YYYY  PIC 9(4).
               10  ENDP-MM    PIC 99.
               10  ENDP-DD    PIC 99.
           05  ENDP-FILLER          PIC X(21).
