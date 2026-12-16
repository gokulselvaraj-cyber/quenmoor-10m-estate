      * ==================================================================
      * COPYBOOK : ENDR07D5 - IBERIA1REINSURANCE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDR07D5.
           05  ENDR-REC-TYPE        PIC X(2).
           05  ENDR-ENDORSEMENT-NO        PIC X(12).
           05  ENDR-REINSURANCE-REF       PIC X(16).
           05  ENDR-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDR-EXPIRY-DATE           PIC 9(8).
           05  ENDR-EXPIRY-DATE-R REDEFINES ENDR-EXPIRY-DATE.
               10  ENDR-YYYY  PIC 9(4).
               10  ENDR-MM    PIC 99.
               10  ENDR-DD    PIC 99.
           05  ENDR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDR-VOYAGE-REF            PIC X(16).
           05  ENDR-CANCELLED-FLAG        PIC X.
           05  ENDR-EFFECTIVE-DATE        PIC 9(8).
           05  ENDR-EFFECTIVE-DATE-R REDEFINES ENDR-EFFECTIVE-DATE.
               10  ENDR-YYYY  PIC 9(4).
               10  ENDR-MM    PIC 99.
               10  ENDR-DD    PIC 99.
           05  ENDR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDR-SURVEYOR-REF          PIC X(12).
           05  ENDR-PORT-OF-LOADING       PIC X(5).
           05  ENDR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDR-FILLER          PIC X(33).
