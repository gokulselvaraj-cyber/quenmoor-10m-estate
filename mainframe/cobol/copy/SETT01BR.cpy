      * ==================================================================
      * COPYBOOK : SETT01BR - APAC TRANSIT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETT01BR.
           05  SETT-REC-TYPE        PIC X(2).
           05  SETT-SETTLEMENT-NO         PIC X(12).
           05  SETT-TRANSIT-REF           PIC X(10).
           05  SETT-VESSEL-NAME           PIC X(40).
           05  SETT-REMARKS               PIC X(120).
           05  SETT-CREATED-TS            PIC X(26).
           05  SETT-STATUS-CODE           PIC X(3).
           05  SETT-CURRENCY-CODE         PIC X(3).
           05  SETT-CANCELLED-FLAG        PIC X.
           05  SETT-VOYAGE-REF            PIC X(16).
           05  SETT-PORT-OF-LOADING       PIC X(5).
           05  SETT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETT-EFFECTIVE-DATE        PIC 9(8).
           05  SETT-EFFECTIVE-DATE-R REDEFINES SETT-EFFECTIVE-DATE.
               10  SETT-YYYY  PIC 9(4).
               10  SETT-MM    PIC 99.
               10  SETT-DD    PIC 99.
           05  SETT-LINE-COUNT            PIC S9(9) COMP.
           05  SETT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETT-FILLER          PIC X(31).
