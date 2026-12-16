      * ==================================================================
      * COPYBOOK : SETO05YF - APAC1OFFSHORE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETO05YF.
           05  SETO-REC-TYPE        PIC X(2).
           05  SETO-SETTLEMENT-NO         PIC X(12).
           05  SETO-OFFSHORE-REF          PIC X(12).
           05  SETO-CANCELLED-FLAG        PIC X.
           05  SETO-VESSEL-NAME           PIC X(40).
           05  SETO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETO-TREATY-REF            PIC X(12).
           05  SETO-PORT-OF-LOADING       PIC X(5).
           05  SETO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETO-PERIL-CODE            PIC X(4).
           05  SETO-EFFECTIVE-DATE        PIC 9(8).
           05  SETO-EFFECTIVE-DATE-R REDEFINES SETO-EFFECTIVE-DATE.
               10  SETO-YYYY  PIC 9(4).
               10  SETO-MM    PIC 99.
               10  SETO-DD    PIC 99.
           05  SETO-SETTLEMENT-DATE       PIC 9(8).
           05  SETO-SETTLEMENT-DATE-R REDEFINES SETO-SETTLEMENT-DATE.
               10  SETO-YYYY  PIC 9(4).
               10  SETO-MM    PIC 99.
               10  SETO-DD    PIC 99.
           05  SETO-CURRENCY-CODE         PIC X(3).
           05  SETO-FILLER          PIC X(31).
