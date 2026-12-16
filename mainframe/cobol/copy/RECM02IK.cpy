      * ==================================================================
      * COPYBOOK : RECM02IK - NORDIC MARINE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM02IK.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECOVERY-NO           PIC X(12).
           05  RECM-MARINE-REF            PIC X(10).
           05  RECM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECM-EFFECTIVE-DATE        PIC 9(8).
           05  RECM-EFFECTIVE-DATE-R REDEFINES RECM-EFFECTIVE-DATE.
               10  RECM-YYYY  PIC 9(4).
               10  RECM-MM    PIC 99.
               10  RECM-DD    PIC 99.
           05  RECM-INSURED-NAME          PIC X(60).
           05  RECM-CARGO-CLASS           PIC X(4).
           05  RECM-EXPIRY-DATE           PIC 9(8).
           05  RECM-EXPIRY-DATE-R REDEFINES RECM-EXPIRY-DATE.
               10  RECM-YYYY  PIC 9(4).
               10  RECM-MM    PIC 99.
               10  RECM-DD    PIC 99.
           05  RECM-CURRENCY-CODE         PIC X(3).
           05  RECM-PRIORITY              PIC S9(9) COMP.
           05  RECM-FILLER          PIC X(36).
