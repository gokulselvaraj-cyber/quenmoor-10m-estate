      * ==================================================================
      * COPYBOOK : AUDO01A8 - APAC OFFSHORE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDO01A8.
           05  AUDO-REC-TYPE        PIC X(2).
           05  AUDO-AUDIT-NO              PIC X(12).
           05  AUDO-OFFSHORE-REF          PIC X(12).
           05  AUDO-SETTLEMENT-DATE       PIC 9(8).
           05  AUDO-SETTLEMENT-DATE-R REDEFINES AUDO-SETTLEMENT-DATE.
               10  AUDO-YYYY  PIC 9(4).
               10  AUDO-MM    PIC 99.
               10  AUDO-DD    PIC 99.
           05  AUDO-VESSEL-NAME           PIC X(40).
           05  AUDO-VOYAGE-REF            PIC X(16).
           05  AUDO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDO-SURVEYOR-REF          PIC X(12).
           05  AUDO-CANCELLED-FLAG        PIC X.
           05  AUDO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDO-FILLER          PIC X(24).
