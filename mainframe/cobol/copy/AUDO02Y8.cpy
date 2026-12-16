      * ==================================================================
      * COPYBOOK : AUDO02Y8 - IBERIA OFFSHORE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDO02Y8.
           05  AUDO-REC-TYPE        PIC X(2).
           05  AUDO-AUDIT-NO              PIC X(12).
           05  AUDO-OFFSHORE-REF          PIC X(16).
           05  AUDO-REMARKS               PIC X(120).
           05  AUDO-INSURED-NAME          PIC X(60).
           05  AUDO-CANCELLED-FLAG        PIC X.
           05  AUDO-VESSEL-NAME           PIC X(40).
           05  AUDO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDO-EFFECTIVE-DATE        PIC 9(8).
           05  AUDO-EFFECTIVE-DATE-R REDEFINES AUDO-EFFECTIVE-DATE.
               10  AUDO-YYYY  PIC 9(4).
               10  AUDO-MM    PIC 99.
               10  AUDO-DD    PIC 99.
           05  AUDO-PORT-OF-LOADING       PIC X(5).
           05  AUDO-TREATY-REF            PIC X(12).
           05  AUDO-FILLER          PIC X(24).
